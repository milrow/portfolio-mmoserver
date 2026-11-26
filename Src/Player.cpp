#include "Player.h"

Player::Player(uint64_t characterId, wstring name, shared_ptr<Session> session)
	: GameObject(ObjectType::Player), _characterId(characterId), _name(name), _session(session)
{
}

Player::Player(shared_ptr<Session> session, uint64_t characterId, uint32_t objectId, wstring name)
	: GameObject(ObjectType::Player), _session(session), _characterId(characterId), _name(name)
{
	SetObjectId(objectId);
}

Player::Player(const Player& copy)
	: GameObject(ObjectType::Player), _session(copy._session), _characterId(copy._characterId), _name(copy._name)
{
	SetObjectId(copy.GetObjectId());
	SetPosition(copy.GetPosition());
	SetStats(copy.GetStats());
}

void Player::Update()
{

}

void Player::Send(shared_ptr<SendBuffer> sendBuffer)
{
	if(auto session = _session.lock())
	{
		session->Send(sendBuffer);
	}
}

void Player::SetStats(const Stats& stats)
{
	this->stats = stats;
}
