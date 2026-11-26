#include "InternalJobManager.h"

void InternalJobManager::Init()
{
	thread workerThread(&InternalJobManager::IntenalJobWorkerThread, this);
	workerThread.detach();
}

void InternalJobManager::IntenalJobWorkerThread()
{
	while (true)
	{
		shared_ptr<InternalJob> job = _queue.Pop();
		if (!job) break;
		
		job->Excute();
	}
}
