#ifndef RANDOMLEVELBUILDER_H
#define RANDOMLEVELBUILDER_H

#include "LevelTools.h"

class Level;
class Robot;

class RandomLevelBuilder{
public:
	RandomLevelBuilder(const LevelTools& newTools);

	Level* build(int levelNumber, Robot* player);

private:
	int getFieldSize(int levelNumber);
	int getStatusExtra(int levelNumber);
	bool isFieldConnected(Level* level);
	void placeFactory(Level* level, int levelNumber);
	void placeWalls(Level* level, int levelNumber);
	void placeExpensiveCells(Level* level);
	bool findFreeCell(Level* level, int minDistance, int& foundX, int& foundY);
	void placeEnemies(Level* level, int levelNumber);
	void placeFriend(Level* level);

	LevelTools tools;
};

#endif