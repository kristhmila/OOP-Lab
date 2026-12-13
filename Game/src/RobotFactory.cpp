#include "RobotFactory.h"
#include "AbilityFactory.h"
#include "Const.h"

RobotFactory::RobotFactory(){
	x = 0;
	y = 0;
	spawnEnemies = FACTORY_DEFAULT_INTERVAL;
	countSteps = 0;
	abilityFactory = nullptr;
	spawnedCount = 0;
}

RobotFactory::~RobotFactory(){
	int i = 0;
	while (i < spawnedCount){
		delete spawnedRobots[i];
		i += 1;
	}
}

void RobotFactory::update(Level* level){
	countSteps = countSteps + 1;
	if (countSteps < spawnEnemies){
		return;
	}
	countSteps = 0;

	Field* field = level->getField();
	bool found = false;
	int spawnX = 0;
	int spawnY = 0;

	spawnX = x - 1;
	spawnY = y;
	if (field->isInside(spawnX, spawnY) && field->isPassable(spawnX, spawnY) && level->findRobotAt(spawnX, spawnY) == nullptr){
		found = true;
	}

	if (found == false){
		spawnX = x + FACTORY_SIZE;
		spawnY = y;
		if (field->isInside(spawnX, spawnY) && field->isPassable(spawnX, spawnY) && level->findRobotAt(spawnX, spawnY) == nullptr){
			found = true;
		}
	}

	if (found == false){
		spawnX = x;
		spawnY = y - 1;
		if (field->isInside(spawnX, spawnY) && field->isPassable(spawnX, spawnY) && level->findRobotAt(spawnX, spawnY) == nullptr){
			found = true;
		}
	}

	if (found == false){
		spawnX = x;
		spawnY = y + FACTORY_SIZE;
		if (field->isInside(spawnX, spawnY) && field->isPassable(spawnX, spawnY) && level->findRobotAt(spawnX, spawnY) == nullptr){
			found = true;
		}
	}

	if (found == false || spawnedCount >= MAX_ROBOTS){
		return;
	}

	Robot* newEnemy = new Robot(SPAWN_ENEMY_HEALTH, SPAWN_ENEMY_ENERGY, SPAWN_ENEMY_EXP_TO_RANK, SPAWN_ENEMY_ATTACK, RobotType::ENEMY);
	if (abilityFactory != nullptr){
		newEnemy->addAbility(abilityFactory->createRandomForEnemy());
	}

	spawnedRobots[spawnedCount] = newEnemy;
	spawnedCount = spawnedCount + 1;
	level->addRobot(newEnemy, spawnX, spawnY);
}

bool RobotFactory::takenCell(int cellX, int cellY){
	if (cellX >= x && cellX < x + FACTORY_SIZE){
		if (cellY >= y && cellY < y + FACTORY_SIZE){
			return true;
		}
	}
	return false;
}