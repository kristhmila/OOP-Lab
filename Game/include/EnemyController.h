#ifndef ENEMYCONTROLLER_H
#define ENEMYCONTROLLER_H

#include "Level.h"
#include "MoveRules.h"
#include "RobotFactory.h"

class EnemyController
{
public:
	void moveEnemies(Level* level, MoveRules* moveRules, int playerIndex, RobotFactory* factory);

private:
	void useAbilities(Level* level, Robot* enemy, Robot* player);
	void useHeal(Level* level, Robot* enemy, int abilityIndex);
	void useTeleport(Level* level, Robot* enemy, Robot* player, int abilityIndex);
};

#endif