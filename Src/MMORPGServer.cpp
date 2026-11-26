#include <iostream>
#include <fstream>
#include <mutex>
#include <chrono>
#include <stdlib.h>
#include <stdio.h>
#include <process.h>
#include <WinSock2.h>
#include <Windows.h>
#include <vector>
#include <thread>
#include <mswsock.h>

#include "JobManager.h"
#include "Protocol.pb.h"
#include "SessionManager.h"
#include "PacketHandler.h"
#include "ClientPacketHandler.gen.h"
#include "DbManager.h"
#include "GameService.h"
#include "InternalJobManager.h"
#include "GameDataManager.h"
#include "WorldManager.h"

#pragma comment(lib, "ws2_32.lib")

#define MAX_SESSSION_COUNT 2000
#define MAX_DB_CONNECTION  5
#define MAX_PACKET_SIZE 1024

using namespace std;

vector<thread> workerThreads;

void WorkThreadMain(LPVOID pComPort);
void LogicTreadMain();
void InitWorkerThreads(HANDLE hComPort);
void LogError(const char* message, int errorCode);
[[noreturn]] void FatalError(const char* message, int errorCode);

mutex logMutex;

int main()
{
	SOCKET lincSock;
	SOCKADDR_IN lincAddr;

	HANDLE hComport;
	DWORD recvBytes = 0;

	WSADATA wsaData;
	const int startupError = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (startupError != 0) {
		LogError("WSAStartup failed", startupError);
		return EXIT_FAILURE;
	}

	hComport = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);

	if (!hComport) {
		const DWORD error = GetLastError();
		LogError("CreateIoCompletionPort failed", error);
		WSACleanup();
		return EXIT_FAILURE;
	}

	SessionManager::GetInstance().Init(MAX_SESSSION_COUNT);

	lincSock = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);
	if (lincSock == INVALID_SOCKET) {
		LogError("WSASocket failed", WSAGetLastError());
		CloseHandle(hComport);
		WSACleanup();
		return 1;
	}

	memset(&lincAddr, 0, sizeof(lincAddr));
	lincAddr.sin_family = AF_INET;
	lincAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	lincAddr.sin_port = htons(atoi("9000"));

	if (::bind(lincSock, (SOCKADDR*)&lincAddr, sizeof(lincAddr)) == SOCKET_ERROR) {
		LogError("bind error", WSAGetLastError());
		closesocket(lincSock);
		CloseHandle(hComport);
		WSACleanup();
		return EXIT_FAILURE;
	}

	if (::listen(lincSock, 5) == SOCKET_ERROR) {
		LogError("listen error", WSAGetLastError());
		closesocket(lincSock);
		CloseHandle(hComport);
		WSACleanup();
		return EXIT_FAILURE;
	}

	thread logicThread;
	try {
		logicThread = thread(LogicTreadMain);
		InitWorkerThreads(hComport);
	} catch (const std::exception& error) {
		FatalError(error.what(), 0);
	}

	while (1) {
		SOCKET clntSocket;
		SOCKADDR_IN clntAddr;
		int addrLen = sizeof(clntAddr);

		clntSocket = accept(lincSock, (SOCKADDR*)&clntAddr, &addrLen);

		if (clntSocket == INVALID_SOCKET) {
			const int error = WSAGetLastError();
			if (error != WSAECONNRESET && error != WSAECONNABORTED &&
				error != WSAEINTR && error != WSAENOBUFS && error != WSAEMFILE &&
				error != WSAEWOULDBLOCK)
				FatalError("accept failed: listener unavailable", error);
			LogError("accept failed: retrying", error);
			this_thread::sleep_for(chrono::milliseconds(100));
			continue;
		}

		std::shared_ptr<Session> session = SessionManager::GetInstance().Pop();

		if (session == nullptr) {
			LogError("Session pool exhausted: connection rejected", 0);
			closesocket(clntSocket);
			continue;
		}
		session->_socket = clntSocket;
		session->AddRef();

		if (!CreateIoCompletionPort((HANDLE)clntSocket, hComport, (ULONG_PTR)session.get(), 0)) {
			const DWORD error = GetLastError();
			LogError("Client IOCP registration failed", error);
			session->Disconnect();
			session->ReleaseRef();
			continue;
		}

		DWORD flags = 0;
		WSABUF wsaBuf;
		wsaBuf.buf = session->_recvBuff.WritePos();
		wsaBuf.len = session->_recvBuff.FreeSize();
		session->AddRef();
		if (SOCKET_ERROR == WSARecv(clntSocket, &wsaBuf, 1, &recvBytes, &flags, &(session->_recvIoInfo.overlapped), NULL)) {
			const int error = WSAGetLastError();
			if (error != WSA_IO_PENDING) {
				LogError("Initial WSARecv failed", error);
				session->Disconnect();
				session->ReleaseRef();
			}
		}
		session->ReleaseRef(); // Release setup reference; pending I/O owns its reference.
	}

	WSACleanup();
}

void InitWorkerThreads(HANDLE hComPort) {
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	for (int i = 0; i < sysInfo.dwNumberOfProcessors; i++) {
		workerThreads.emplace_back(WorkThreadMain, hComPort);
	}
}

void InitPacketHandler()
{
	ClientPacketHandler::Init();

	DbPacketHandler::Init();
}

void InitManager()
{
	DbManager::GetInstance().Init(MAX_DB_CONNECTION);
	InternalJobManager::GetInstance().Init();
	GameDataManager::GetInstance().Load();
	WorldManager::GetInstance().Init();
}

void WorkThreadMain(LPVOID pComPort) {
	HANDLE hComPort = (HANDLE)pComPort;
	DWORD bytesTrans;
	LPPER_IO_DATA ioData = nullptr;
	Session* session = nullptr;

	while (true) {
		bytesTrans = 0;
		ioData = nullptr;
		session = nullptr;
		BOOL res = GetQueuedCompletionStatus(hComPort, &bytesTrans, (PULONG_PTR)&session, (LPOVERLAPPED*)&ioData, INFINITE);

		const DWORD error = res ? ERROR_SUCCESS : GetLastError();
		if (!ioData) FatalError("IOCP returned no I/O completion", error);
		if (!session) FatalError("IOCP completion has no session", ERROR_INVALID_DATA);
		if (!res) LogError("Asynchronous socket I/O failed", error);
		if (!res || (ioData->ioType == IO_TYPE::RECV && bytesTrans == 0)) {
			if (session) {
				uint32_t id = session->_sessionId;
				GameService::GetInstance().LeaveGame(id);
				session->Disconnect();
				session->ReleaseRef();
			}
			continue;
		}

		if (ioData->ioType == IO_TYPE::RECV) {
			bool invalidPacket = false;

			if (session->_recvBuff.OnWrite(bytesTrans) == false) {
				LogError("Receive buffer overflow: disconnecting", 0);
				uint32_t id = session->_sessionId;
				GameService::GetInstance().LeaveGame(id);
				session->Disconnect();
				session->ReleaseRef();
				continue;
			}

			while (true)
			{
				int dataSize = session->_recvBuff.DataSize();
				if (dataSize < sizeof(PacketHeader)) {
					break;
				}

				PacketHeader* header = reinterpret_cast<PacketHeader*>(session->_recvBuff.ReadPos());
				const size_t packetSize = header->size;

				if(packetSize < sizeof(PacketHeader) || packetSize > MAX_PACKET_SIZE) {
					invalidPacket = true;
					break;
				}

				if (dataSize < packetSize) {
					break;
				}

				int payloadSize = header->size - sizeof(PacketHeader);
				vector<char> payload(payloadSize);

				memcpy(payload.data(), session->_recvBuff.ReadPos() + sizeof(PacketHeader), payloadSize);
				auto newJob = make_shared<Job>();
				newJob->kind = JobKind::CientPacket;
				newJob->sessionId = session->_sessionId;
				newJob->protocolId = header->protocolId;
				newJob->rawData = move(payload);
				newJob->len = payloadSize;

				JobManager::GetInstance().PushJob(newJob);

				session->_recvBuff.OnRead(header->size);
			}

			if (invalidPacket) {
				LogError("Invalid packet size: disconnecting", 0);
				uint32_t id = session->_sessionId;
				GameService::GetInstance().LeaveGame(id);
				session->Disconnect();
				session->ReleaseRef();
				continue;
			}

			session->_recvBuff.Clean();

			DWORD flags = 0;
			WSABUF wsaBuf;
			wsaBuf.buf = session->_recvBuff.WritePos();
			wsaBuf.len = session->_recvBuff.FreeSize();
			session->AddRef();
			if (SOCKET_ERROR == WSARecv(session->_socket, &(wsaBuf), 1, NULL, &flags, &(session->_recvIoInfo.overlapped), NULL)) {
				const int error = WSAGetLastError();
				if (error != WSA_IO_PENDING) {
					LogError("WSARecv failed: disconnecting", error);
					GameService::GetInstance().LeaveGame(session->_sessionId);
					session->Disconnect();
					session->ReleaseRef();
				}
			}

			session->ReleaseRef();
		}

		else if (ioData->ioType == IO_TYPE::SEND) {
			{
				lock_guard<mutex> lock(session->_sendLock);
				session->ClearSending();
				session->FlushSend();
			}
			session->ReleaseRef();
		}
	}
}

void LogicTreadMain()
{
	while (true)
	{
		shared_ptr<Job> job = JobManager::GetInstance().PopJob();
		if (!job) continue;

		shared_ptr<Session> session = SessionManager::GetInstance().Find(job->sessionId);
		if (!session) continue;

		switch (job->kind)
		{
		case JobKind::CientPacket:
			ClientPacketHandler::HandlePacket(session, (BYTE*)job->rawData.data(), job->len, job->protocolId);
			break;
		case JobKind::SendPacket:
			SendPacketHandler::HandlePacket(session, (BYTE*)job->rawData.data(), job->len, job->protocolId);
			break;
		case JobKind::DbResult:
			DbPacketHandler::HandlePacket(session, (BYTE*)job->rawData.data(), job->len, job->protocolId);
			break;
		}
	}

}

[[noreturn]] void FatalError(const char* message, int errorCode) {
	LogError(message, errorCode);
	// No cooperative shutdown exists yet. Avoid destruction of live thread state.
	ExitProcess(EXIT_FAILURE);
}

void LogError(const char* message, int errorCode) {
	lock_guard<mutex> lock(logMutex);

	cerr << message << " Error Code: " << errorCode << endl;

	ofstream logFile("error_log.txt", ios::app);

	if(!logFile.is_open()) {
		cerr << "Failed to open error_log.txt" << endl;
		return;
	}

	logFile << message << " Error Code: " << errorCode << endl;
	if (!logFile) cerr << "Failed to write error_log.txt" << endl;
}
