#ifndef MOVERULES_H
#define MOVERULES_H

#include "Level.h"
#include "RobotFactory.h"
#include "InteractResult.h"

class MoveRules{
public:
	InteractResult tryMove(Level* level, int robotIndex, int newX, int newY, RobotFactory* factory);
	InteractResult moveWithSpeed(Level* level, int robotIndex, int dx, int dy, RobotFactory* factory);
};

#endif