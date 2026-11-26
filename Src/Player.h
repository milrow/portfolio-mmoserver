#pragma once

#include <string>

#include "GameObject.h"
#include "Session.h"
#include "Stats.h"

using namespace std;

class Player : public GameObject
{
private:
	weak_ptr<Session> _session;

	//uint64_t accountId;

	uint64_t _characterId;
	wstring _name;

	Stats stats = Stats();

public:
	Player(uint64_t characterId, wstring name, shared_ptr<Session> session);
	Player(shared_ptr<Session> session, uint64_t characterId, uint32_t objectId, wstring name = L"");
	Player(const Player& copy);
	virtual ~Player() {}

public:
	virtual void Update() override;
	void Send(shared_ptr<SendBuffer> sendBuffer);
	uint64_t GetCharacterID() { return _characterId; }

	Stats GetStats() const { return stats; }
	void SetStats(const Stats& stats);
};

