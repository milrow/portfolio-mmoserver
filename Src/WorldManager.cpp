#include "WorldManager.h"
#include "GameDataManager.h"
#include "ObjectManager.h"

void WorldManager::Init()
{
	int size = GameDataManager::GetInstance().GetMonsterSpawnSize();
	for(int i = 0; i < size; ++i)
	{
		GameData::MonsterSpawn* spawnInfo =  GameDataManager::GetInstance().FindMonsterSpawn(i);
		if(spawnInfo == nullptr)
		{
			continue;
		}

		auto monsterData = GameDataManager::GetInstance().FindMonster(spawnInfo->monster_idx());
		if(monsterData == nullptr)
		{
			continue;
		}

		auto monster = ObjectManager::GetInstance().SpawnMonster(*monsterData);
		if(monster == nullptr)
		{
			continue;
		}

		Position pos = Position(spawnInfo->pos_x(), spawnInfo->pos_y(), spawnInfo->pos_z());
		monster->SetPosition(pos);
	}
}
