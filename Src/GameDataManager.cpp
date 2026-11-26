#include "GameDataManager.h"

 vector<uint8_t > GameDataManager::ReadFileToBuffer(const string& path)
{
	ifstream file(path, ios::binary | ios::ate);
	if (!file.is_open())
	{
		throw runtime_error("Failed to open file: " + path);
	}
	streamsize size = file.tellg();

	if(size <= 0)
	{
		throw runtime_error("File is empty or error occurred: " + path);
	}

	file.seekg(0, ios::beg);
	vector<uint8_t> buffer(size);

	if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
	{
		throw runtime_error("Failed to read file: " + path);
	}
	return buffer;
}

void GameDataManager::Load()
{
	LoadMonsterData();
	LoadMonsterSpawnData();
}

GameData::Monster* GameDataManager::FindMonster(uint32_t id) const
{
	if(_monsters.find(id) != _monsters.end())
	{
		return const_cast<GameData::Monster*>(_monsters.at(id));
	}

	return nullptr;
}

GameData::MonsterSpawn* GameDataManager::FindMonsterSpawn(uint32_t idx) const
{
	if(_monsterSpawns.find(idx) != _monsterSpawns.end())
	{
		return const_cast<GameData::MonsterSpawn*>(_monsterSpawns.at(idx));
	}

	return nullptr;
}

bool GameDataManager::LoadMonsterData()
{
	_monsterBuffer = ReadFileToBuffer("DataConverter/GameData/Bin/Monster.bin");

	flatbuffers::Verifier verifier(_monsterBuffer.data(), _monsterBuffer.size());
	if (!GameData::VerifyMonsterTableBuffer(verifier))
		return false;

	const GameData::MonsterTable* table = GameData::GetMonsterTable(_monsterBuffer.data());

	for (const GameData::Monster* monster : *table->monsters())
	{
		_monsters.emplace(monster->id(), monster);
	}

	return false;
}

bool GameDataManager::LoadMonsterSpawnData()
{
	_monsterSpawnBuffer = ReadFileToBuffer("DataConverter/GameData/Bin/MonsterSpawn.bin");

	flatbuffers::Verifier verifier(_monsterSpawnBuffer.data(), _monsterSpawnBuffer.size());
	if(!GameData::VerifyMonsterSpawnTableBuffer(verifier))
		return false;

	const GameData::MonsterSpawnTable* table = GameData::GetMonsterSpawnTable(_monsterSpawnBuffer.data());

	for(const GameData::MonsterSpawn* spawn : *table->monster_spawns())
	{
		_monsterSpawns.emplace(spawn->idx(), spawn);
	}

	return false;
}
