#ifndef ROBOTFACTORY_H
#define ROBOTFACTORY_H

#include "Level.h"
#include "Const.h"

class AbilityFactory;

class RobotFactory{
public:
	RobotFactory();
	~RobotFactory();

	void setPosition(int newX, int newY) { x = newX; y = newY; }
	void setspawnEnemies(int newTime) { spawnEnemies = newTime; }
	void setAbilityFactory(AbilityFactory* newAbilityFactory) { abilityFactory = newAbilityFactory; }

	void update(Level* level);
	bool takenCell(int cellX, int cellY);
	int getX() const { return x; }
	int getY() const { return y; }
	int getInterval() const { return spawnEnemies; }
	int getCountSteps() const { return countSteps; }
	void setCountSteps(int value) { countSteps = value; }

private:
	int x;
	int y;
	int spawnEnemies;
	int countSteps;
	AbilityFactory* abilityFactory;
	Robot* spawnedRobots[MAX_ROBOTS];
	int spawnedCount;
};

#endif