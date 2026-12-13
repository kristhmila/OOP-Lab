#ifndef GAMEPATH_H
#define GAMEPATH_H

#include "GameTurn.h"
#include "Printer.h"
#include "InputHandler.h"
#include "Level.h"
#include "RobotFactory.h"
#include "LevelOutcome.h"

class GamePath{
public:
	LevelOutcome run(GameTurn* turnManager, Printer* printer, InputHandler* input, Level* level, RobotFactory* factory);

private:
	void handleAbility(int abilityIndex, GameTurn* turnManager, Printer* printer, InputHandler* input);
	void handleRankUp(GameTurn* turnManager, Printer* printer, InputHandler* input, Level* level);
};

#endif