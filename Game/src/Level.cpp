#include "Level.h"
#include "RobotFactory.h"
#include <cstddef>

Level::Level(int width, int height){
	field = new Field(width, height);
	factory = new RobotFactory();
	robotCount = 0;
}

Level::~Level(){
	int i = 0;
	while (i < robotCount){
		if (isOwned[i]){
			delete robots[i];
		}
		i += 1;
	}
	delete factory;
	delete field;
}

void Level::addRobot(Robot* robot, int x, int y){
	if (robotCount >= MAX_ROBOTS){
		return;
	}
	robot->setPosition(x, y);
	robots[robotCount] = robot;
	isOwned[robotCount] = false;
	robotCount += 1;
}

void Level::addOwnedRobot(Robot* robot, int x, int y){
	if (robotCount >= MAX_ROBOTS){
		delete robot;
		return;
	}
	addRobot(robot, x, y);
	isOwned[robotCount - 1] = true;
}

void Level::moveRobot(Robot* robot, int x, int y){
	robot->setPosition(x, y);
	field->onRobotEnter(x, y, *robot);
}

Robot* Level::findRobotAt(int x, int y){
	int i = 0;
	while (i < robotCount){
		if (robots[i]->getX() == x){
			if (robots[i]->getY() == y){
				if (robots[i]->isAlive()){
					return robots[i];
				}
			}
		}
		i = i + 1;
	}
	return nullptr;
}

bool Level::isCellFree(int x, int y){
	if (field->isInside(x, y) == false){
		return false;
	}
	if (field->isPassable(x, y) == false){
		return false;
	}
	if (factory != nullptr && factory->takenCell(x, y)){
		return false;
	}
	if (findRobotAt(x, y) != nullptr){
		return false;
	}
	return true;
}