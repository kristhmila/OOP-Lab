#include "MoveRules.h"
#include <cstddef>

InteractResult MoveRules::tryMove(Level* level, int robotIndex, int newX, int newY, RobotFactory* factory){
	Robot* robot = level->getRobot(robotIndex);
	Field* field = level->getField();

	if (robot->canMove() == false){  
		return InteractResult::MOVE_BLOCKED;
	}

	if (field->isInside(newX, newY) == false){
		return InteractResult::NONE;
	}

	if (field->isPassable(newX, newY) == false){
		return InteractResult::NONE;
	}

	if (factory->takenCell(newX, newY)){
		return InteractResult::NONE;
	}

	Robot* otherRobot = level->findRobotAt(newX, newY);

	if (otherRobot != nullptr && otherRobot != robot){
		return robot->interact(*otherRobot);
	}

	level->moveRobot(robot, newX, newY); 
	return InteractResult::NONE;
}

InteractResult MoveRules::moveWithSpeed(Level* level, int robotIndex, int dx, int dy, RobotFactory* factory){
	Robot* robot = level->getRobot(robotIndex);
	Field* field = level->getField();

	if (robot->canMove() == false){
		return InteractResult::MOVE_BLOCKED;
	}

	int movePoints = robot->getSpeed();

	while (movePoints > 0){
		int newX = robot->getX() + dx;
		int newY = robot->getY() + dy;

		if (field->isInside(newX, newY) == false){
			break;
		}
		if (field->isPassable(newX, newY) == false){
			break;
		}
		if (factory->takenCell(newX, newY)){
			break;
		}

		int cost = field->getCostToReach(newX, newY);
		if (cost > movePoints){
			break;
		}

		Robot* otherRobot = level->findRobotAt(newX, newY);
		if (otherRobot != nullptr && otherRobot != robot){ 
			return robot->interact(*otherRobot);
		}

		level->moveRobot(robot, newX, newY);
		movePoints = movePoints - cost;
		if (robot->canMove() == false){ 
			break;
		}
	}

	return InteractResult::NONE;
}