#include "AbilityFactory.h"
#include "AroundStrikeAbility.h"
#include "LongStrikeAbility.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "Const.h"

AbilityFactory::AbilityFactory(RandomGenerator* newRandomGenerator, StatusFactory* newStatusFactory){
	randomGenerator = newRandomGenerator;
	statusFactory = newStatusFactory;
}

Ability* AbilityFactory::create(AbilityType type){
	switch (type){
	case AbilityType::AROUND_STRIKE:
		return new AroundStrikeAbility(statusFactory);
	case AbilityType::LONG_STRIKE:
		return new LongStrikeAbility(statusFactory);
	case AbilityType::HEAL:
		return new HealAbility(statusFactory);
	case AbilityType::TELEPORT:
		return new TeleportAbility();
	}
	return nullptr;
}

Ability* AbilityFactory::createRandomForEnemy(){
	switch (randomGenerator->getInt(0, ENEMY_ABILITY_VARIANTS - 1)){
	case 0:
		return create(AbilityType::HEAL);
	case 1:
		return create(AbilityType::TELEPORT);
	}
	return create(AbilityType::HEAL);
}