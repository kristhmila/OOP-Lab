#ifndef GAMETURN_H
#define GAMETURN_H

#include "Level.h"
#include "MoveRules.h"
#include "EnemyController.h"
#include "RobotFactory.h"
#include "AbilityFactory.h"
#include "InteractResult.h"
#include "AbilityResult.h"

class GameTurn{
public:
	GameTurn(int startPlayerIndex, int startEnergyRestoreAmount);

	void setAbilityFactory(AbilityFactory* newAbilityFactory) { abilityFactory = newAbilityFactory; }
	void setLevel(Level* newLevel) { level = newLevel; robotFactory = newLevel->getFactory(); }

	InteractResult runTurn(int dx, int dy);
	AbilityResult useAbility(int abilityIndex, int cellX, int cellY);
	bool abilityNeedsCell(int abilityIndex);

	int getRankRewards();
	void applyRankUpChoice(AbilityType type);

	bool isPlayerAlive();
	bool areAllEnemiesDefeated();

private:
	void restoreEnergyAll();
	void endTurnAll();

	Level* level;
	MoveRules moveRules;
	EnemyController enemyController;
	RobotFactory* robotFactory;
	AbilityFactory* abilityFactory;
	int playerIndex;
	int energyRestoreNum;
};

#endif