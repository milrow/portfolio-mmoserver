#pragma once

#include <cstdint>

struct DamageInfo
{
	uint32_t amount;
};

struct DamageResult
{

	bool killed;
};

class Stats
{
public:
	Stats() {}
	Stats(
		const uint32_t hp, 
		const uint32_t maxHp, 
		const uint32_t mp, 
		const uint32_t maxMp, 
		const uint32_t attack, 
		const uint32_t defense, 
		const float speed);

	Stats& operator=(const Stats&) = default;

public:
	uint32_t HP() const { return hp; }
	uint32_t MP() const { return mp; }
	uint32_t Attack() const { return attack; }
	uint32_t Defense() const { return defense; }

	bool IsDead() const { return hp <= 0; }

	DamageResult TakeDamage(const DamageInfo& info);

private:
	uint32_t hp = 0;
	uint32_t maxHp = 0;
	uint32_t mp = 0;
	uint32_t maxMp = 0;
	uint32_t attack = 0;
	uint32_t defense = 0;
	float speed = 0;
};

