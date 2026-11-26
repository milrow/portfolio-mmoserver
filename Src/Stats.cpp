#include "Stats.h"

Stats::Stats(
	const uint32_t hp,
	const uint32_t maxHp,
	const uint32_t mp,
	const uint32_t maxMp,
	const uint32_t attack,
	const uint32_t defense,
	const float speed)
	: hp(hp), maxHp(maxHp), mp(mp), maxMp(maxMp), attack(attack), defense(defense), speed(speed)
{
}

DamageResult Stats::TakeDamage(const DamageInfo& info)
{
	if (info.amount >= hp)
	{
		hp = 0;
	}
	else
	{
		hp -= info.amount;
	}
	return DamageResult{IsDead()};
}
