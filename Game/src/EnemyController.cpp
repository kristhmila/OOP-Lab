#include "EnemyController.h"
#include "MathUtils.h"
#include "Const.h"

void EnemyController::moveEnemies(Level* level, MoveRules* movement, int playerIndex, RobotFactory* factory){
	Robot* player = level->getRobot(playerIndex);

	int i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);

		if (i == playerIndex || robot->getType() == RobotType::FRIEND || robot->isAlive() == false){
			i += 1;
			continue;
		}

		useAbilities(level, robot, player);

		int dx = 0;
		if (robot->getX() < player->getX()){
			dx = 1;
		}
		else if (robot->getX() > player->getX()){
			dx = -1;
		}

		int dy = 0;
		if (robot->getY() < player->getY()){
			dy = 1;
		}
		else if (robot->getY() > player->getY()){
			dy = -1;
		}

		if (dx != 0){
			movement->tryMove(level, i, robot->getX() + dx, robot->getY(), factory);
		}
		else if (dy != 0){
			movement->tryMove(level, i, robot->getX(), robot->getY() + dy, factory);
		}

		i += 1;
	}
}

void EnemyController::useAbilities(Level* level, Robot* enemy, Robot* player){
	int i = 0;
	while (i < enemy->getAbilityCount()){
		switch (enemy->getAbility(i)->getType()){
		case AbilityType::HEAL:
			useHeal(level, enemy, i);
			break;
		case AbilityType::TELEPORT:
			useTeleport(level, enemy, player, i);
			break;
		default:
			break;
		}
		i += 1;
	}
}

void EnemyController::useHeal(Level* level, Robot* enemy, int abilityIndex){
	while (enemy->isFullHealth() == false){
		AbilityResult result = enemy->useAbility(abilityIndex, level, 0, 0);
		if (result != AbilityResult::USED){
			break;
		}
	}
}

void EnemyController::useTeleport(Level* level, Robot* enemy, Robot* player, int abilityIndex){
	int currentDistance = MathUtils::cellDistance(enemy->getX(), enemy->getY(), player->getX(), player->getY());
	if (currentDistance <= 1){
		return;
	}

	int bestX = enemy->getX();
	int bestY = enemy->getY();
	int bestDistance = currentDistance;

	int y = enemy->getY() - TELEPORT_RADIUS;
	while (y <= enemy->getY() + TELEPORT_RADIUS){
		int x = enemy->getX() - TELEPORT_RADIUS;
		while (x <= enemy->getX() + TELEPORT_RADIUS){
			if (level->isCellFree(x, y)){
				int distance = MathUtils::cellDistance(x, y, player->getX(), player->getY());
				if (distance < bestDistance){
					bestDistance = distance;
					bestX = x;
					bestY = y;
				}
			}
			x += 1;
		}
		y += 1;
	}

	if (bestDistance < currentDistance){
		enemy->useAbility(abilityIndex, level, bestX, bestY);
	}
}