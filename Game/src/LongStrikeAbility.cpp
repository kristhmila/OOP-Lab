#include "LongStrikeAbility.h"
#include "Robot.h"
#include "Level.h"
#include "MathUtils.h"
#include "StatusFactory.h"

LongStrikeAbility::LongStrikeAbility(StatusFactory* newStatusFactory){
	radius = LONG_STRIKE_RADIUS;
	damage = LONG_STRIKE_DAMAGE;
	statusFactory = newStatusFactory;
	upgrades = 0;
}

bool LongStrikeAbility::use(Robot& user, Level* level, int cellX, int cellY){
	Robot* victim = level->findRobotAt(cellX, cellY);
	if (victim == nullptr || victim == &user){
		return false;
	}

	int distance = MathUtils::cellDistance(user.getX(), user.getY(), cellX, cellY);
	if (distance > radius){
		return false;
	}

	user.dealDamage(*victim, damage); 

	if (victim->isAlive()) {
		victim->addStatus(statusFactory->create(StatusType::BURN, LONG_STRIKE_BURN_TURNS));
	}
	return true;
}

void LongStrikeAbility::upgrade(){
	upgrades += 1;
	damage += LONG_STRIKE_DAMAGE_UPGRADE;
}