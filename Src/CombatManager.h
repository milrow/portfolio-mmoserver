#pragma once

#include "Player.h"
#include "Monster.h"



class CombatManager
{
public:
	static CombatManager& GetInstance()
	{
		static CombatManager instance;
		return instance;
	}

public:
	vector<DamageResult> TryAttack(uint32_t attackerId, vector<uint32_t> candidates, Direction direction);
	DamageResult ResolveAttack(GameObject& attacker, GameObject& defender);

	bool IsInRange(const Position attackerPos, const Position targetPos, float range);
	bool CanHit(GameObject& attacker, GameObject& target, Direction direction) const;
private:

};

