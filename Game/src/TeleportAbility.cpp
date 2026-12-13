#include "TeleportAbility.h"
#include "Robot.h"
#include "Level.h"
#include "MathUtils.h"

TeleportAbility::TeleportAbility(){
	radius = TELEPORT_RADIUS;
	energyCost = TELEPORT_COST;
	upgrades = 0;
}

bool TeleportAbility::use(Robot& user, Level* level, int cellX, int cellY){
	int distance = MathUtils::cellDistance(user.getX(), user.getY(), cellX, cellY);
	if (distance > radius){
		return false;
	}

	if (level->isCellFree(cellX, cellY) == false){
		return false;
	}

	level->moveRobot(&user, cellX, cellY);
	return true;
}

void TeleportAbility::upgrade(){
	upgrades += 1;
	energyCost = energyCost - TELEPORT_COST_UPGRADE;
	if (energyCost < TELEPORT_MIN_COST){
		energyCost = TELEPORT_MIN_COST;
	}
}