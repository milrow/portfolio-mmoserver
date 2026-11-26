#pragma once

#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>
#include <atomic>
#include <memory>
#include <mutex>


#include "GameObject.h"
#include "Player.h"
#include "Monster.h"

#include "GameDataManager.h"

using namespace std;

struct PlayerPositionSnapshot
{
	uint32_t characterId;
	Position position;
};

class ObjectManager
{
private:
	atomic<uint32_t> _idGenerator{ 1 };
	unordered_map<uint32_t, shared_ptr<GameObject>> _objects;
	unordered_set<uint32_t> _dirtyPositionObjects;
	shared_mutex _mutex;

private:
	ObjectManager() {}
	ObjectManager(const ObjectManager& ref) {}
	ObjectManager& operator=(const ObjectManager& ref) {}
	~ObjectManager() {}

public:
	static ObjectManager& GetInstance()
	{
		static ObjectManager _instance;
		return _instance;
	}

public:
	shared_ptr<Player> SpawnPlayer(shared_ptr<Session> session, uint64_t characterId, wstring name);
	bool RemovePlayer(uint32_t playerId);
	
	shared_ptr<Monster> SpawnMonster(GameData::Monster& data);
	
	void Despawn(uint32_t objectId);

	shared_ptr<GameObject> Find(uint32_t objectId);

	void UpdatePlayerPosition(uint32_t objectId, const Position& position);
	vector<PlayerPositionSnapshot> FlushDirtyPlayerPositions();

	
};

