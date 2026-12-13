#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <string>
#include "Command.h"
#include "ControlConfig.h"
#include "MenuChoice.h"
#include "AbilityType.h"

class InputHandler{
public:
	Command readCommand();
	bool readMenuChoice(MenuChoice& choice);
	bool readAbilityChoice(AbilityType& type);
	bool readCell(int& cellX, int& cellY);

	bool loadControls(const std::string& path, std::string& errorText);
	std::string getControlsHelp() const { return controls.getHelp(); }

private:
	char readKey();
	bool readNumber(int& value);

	ControlConfig controls;
};

#endif