#pragma once

#include <vector>
#include <unordered_map>

#include <iostream>
#include <fstream>

#include <flatbuffers/flatbuffers.h>
#include "GeneratedFlatBuffers/Monster_generated.h"
#include "GeneratedFlatBuffers/MonsterSpawn_generated.h"

using namespace std;

//vector<uint8_t > ReadFileToBuffer(const string& path)
//{
//	ifstream file(path, ios::binary | ios::ate);
//	if (!file.is_open())
//	{
//		throw runtime_error("Failed to open file: " + path);
//	}
//	streamsize size = file.tellg();
//
//	if(size <= 0)
//	{
//		throw runtime_error("File is empty or error occurred: " + path);
//	}
//
//	file.seekg(0, ios::beg);
//	vector<uint8_t> buffer(size);
//
//	if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
//	{
//		throw runtime_error("Failed to read file: " + path);
//	}
//	return buffer;
//}

class GameDataManager
{
public:
	static GameDataManager& GetInstance()
	{
		static GameDataManager instance;
		return instance;
	}

	void Load();

	GameData::Monster* FindMonster(uint32_t id) const;
	GameData::MonsterSpawn* FindMonsterSpawn(uint32_t idx) const;

	int GetMonsterSpawnSize() const { return _monsterSpawns.size(); }

private:
	inline vector<uint8_t> ReadFileToBuffer(const string& path);

	bool LoadMonsterData();
	bool LoadMonsterSpawnData();

	/*template<typename DataName>
	bool LoadData(const string& filePath, vector<uint8_t>& buffer, unordered_map<uint32_t, const DataName*>& dataMap)
	{
		buffer = ReadFileToBuffer(filePath);
		flatbuffers::Verifier verifier(buffer.data(), buffer.size());
		if (!GameData::VerifyMonsterTableBuffer(verifier))
			return false;
		const GameData::MonsterTable* table = GameData::GetMonsterTable(buffer.data());
		for (const DataName* data : *table->monsters())
		{
			dataMap.emplace(data->id(), data);
		}
		return true;
	}*/

private:
	vector<uint8_t> _monsterBuffer;
	unordered_map<uint32_t, const GameData::Monster*> _monsters;

	vector<uint8_t> _monsterSpawnBuffer;
	unordered_map<uint32_t, const GameData::MonsterSpawn*> _monsterSpawns;
};
