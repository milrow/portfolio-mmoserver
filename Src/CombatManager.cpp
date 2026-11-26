#include "CombatManager.h"
#include "ObjectManager.h"

float ATTACK_RANGE = 5.0f;

vector<DamageResult> CombatManager::TryAttack(uint32_t attackerId, vector<uint32_t> candidates, Direction direction)
{
	vector<DamageResult> results;

	ObjectManager& objectManager = ObjectManager::GetInstance();
	shared_ptr<Player> attacker = dynamic_pointer_cast<Player>(objectManager.Find(attackerId));

	if(attacker == nullptr)
	{
		return results;
	}

	Position attackPos = attacker->GetPosition();
	
	for (int i = 0; i < candidates.size(); i++)
	{
		shared_ptr<Monster> target = dynamic_pointer_cast<Monster>(objectManager.Find(candidates[i]));
		Position targetPos = target->GetPosition();

		if (IsInRange(attackPos, targetPos, ATTACK_RANGE) && CanHit(*attacker, *target, direction))
		{
			results.push_back(target->TakeDamage(DamageInfo{ attacker->GetStats().Attack() }));
		}
	}

	return results;
}

DamageResult CombatManager::ResolveAttack(GameObject& attacker, GameObject& defender)
{
	/*switch (attacker.GetObjectType())
	{
	case ObjectType::Player:
		break;
	case ObjectType::Monster:
	default:
		break;
	}
	attacker.GetObjectType();*/

	Player* playerAttacker = dynamic_cast<Player*>(&attacker);
	Monster* monsterDefender = dynamic_cast<Monster*>(&defender);

	uint32_t attackPower = playerAttacker->GetStats().Attack();

	DamageInfo damageInfo{
		attackPower
	};

	return monsterDefender->TakeDamage(damageInfo);
}

bool CombatManager::IsInRange(const Position attackerPos, const Position targetPos, float range)
{
	


	return false;
}

bool CombatManager::CanHit(GameObject& attacker, GameObject& target, Direction direction) const
{
	shared_ptr<Monster> targetPtr = dynamic_pointer_cast<Monster>(ObjectManager::GetInstance().Find(target.GetObjectId()));
	
	if (targetPtr->GetStats().IsDead())
	{
		return false;
	}


	return false;
}
