#include "Monster.h"

Monster::Monster(GameData::Monster& data)
	: GameObject(ObjectType::Monster)
	, stats(
		Stats(
			data.max_hp(),
			data.max_hp(),
			data.max_mp(),
			data.max_mp(),
			data.attack(),
			data.defense(),
			data.speed()
		)
	)
	, _monsterId(data.id())
	, exp(data.exp())
{
	 
}




DamageResult Monster::TakeDamage(const DamageInfo& info)
{
     DamageResult result = stats.TakeDamage(info);

	 if (result.killed)
	 {
	 }

	 return result;
}

void Monster::Heal(uint32_t healAmount)
{
	/*hp += healAmount;
	if (hp > maxHp)
	{
		hp = maxHp;
	}*/
}

void Monster::Dead()
{
}
