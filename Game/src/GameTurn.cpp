#include "GameTurn.h"

GameTurn::GameTurn(int startPlayerIndex, int startEnergyRestoreAmount){
	level = nullptr;
	robotFactory = nullptr;
	abilityFactory = nullptr;
	playerIndex = startPlayerIndex;
	energyRestoreNum = startEnergyRestoreAmount;
}

InteractResult GameTurn::runTurn(int dx, int dy){
	InteractResult result = InteractResult::NONE;

	if (dx != 0 || dy != 0){ 
		result = moveRules.moveWithSpeed(level, playerIndex, dx, dy, robotFactory);
	}

	if (isPlayerAlive() == false){
		return result;
	}

	enemyController.moveEnemies(level, &moveRules, playerIndex, robotFactory);
	robotFactory->update(level);
	restoreEnergyAll();
	endTurnAll();

	return result;
}

AbilityResult GameTurn::useAbility(int abilityIndex, int cellX, int cellY){
	Robot* player = level->getRobot(playerIndex);
	return player->useAbility(abilityIndex, level, cellX, cellY);
}

bool GameTurn::abilityNeedsCell(int abilityIndex){
	Robot* player = level->getRobot(playerIndex);
	return player->abilityNeedsCell(abilityIndex);
}
int GameTurn::getRankRewards(){ 
	Robot* player = level->getRobot(playerIndex);
	return player->getRankRewards();
}

void GameTurn::applyRankUpChoice(AbilityType type){
	Robot* player = level->getRobot(playerIndex);
	bool done = false;

	if (player->hasAbility(type)){
		done = player->upgradeAbility(type); 
	}
	else if (abilityFactory != nullptr){
		done = player->addAbility(abilityFactory->create(type));
	}

	if (done){
		player->useRankReward();
	}
}
bool GameTurn::isPlayerAlive(){
	Robot* player = level->getRobot(playerIndex);
	if (player == nullptr){
		return false;
	}
	return player->isAlive();
}

bool GameTurn::areAllEnemiesDefeated(){
	int i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);
		if (robot->getType() == RobotType::ENEMY && robot->isAlive()){
			return false;
		}
		i +=1;
	}
	return true;
}

void GameTurn::restoreEnergyAll(){
	int i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);
		robot->restoreEnergy(energyRestoreNum);
		i +=1;
	}
}

void GameTurn::endTurnAll(){
	int i = 0;
	while (i < level->countRobot()){ 
		Robot* robot = level->getRobot(i);
		if (robot->isAlive()){
			robot->endTurn();
		}
		i += 1;
	}
}