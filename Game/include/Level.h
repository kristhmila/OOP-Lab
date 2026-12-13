#ifndef LEVEL_H
#define LEVEL_H

#include "Field.h"
#include "Robot.h"
#include "Const.h"

class RobotFactory;

class Level{
public:
	Level(int width, int height);
	~Level();

	void addRobot(Robot* robot, int x, int y);
	void addOwnedRobot(Robot* robot, int x, int y);
	void moveRobot(Robot* robot, int x, int y);
	Robot* findRobotAt(int x, int y);
	bool isCellFree(int x, int y);

	int countRobot() { return robotCount; }
	Robot* getRobot(int index) { return robots[index]; }
	Field* getField() { return field; }
	RobotFactory* getFactory() { return factory; }

private:
	Field* field;
	RobotFactory* factory;
	Robot* robots[MAX_ROBOTS];
	bool isOwned[MAX_ROBOTS];
	int robotCount;
};

#endif