#pragma once

#include "GameObject.h"
#include "GameDataManager.h"
#include "Stats.h"

class Monster : public GameObject
{
private:
	//string _name;
	uint32_t _monsterId;
	uint32_t exp = 0;
	uint16_t level = 1;
	Stats stats;

public:
	Monster(GameData::Monster& data);
	~Monster() {}
	void Update() override
	{
		// Monster-specific update logic
	}

	DamageResult TakeDamage(const DamageInfo& info);
	void Heal(uint32_t healAmount);
	void Dead();

	Stats GetStats() { return stats; }
};



