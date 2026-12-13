#ifndef CONTROLCONFIG_H
#define CONTROLCONFIG_H

#include <string>
#include "Command.h"
#include "Const.h"

class ControlConfig{
public:
	ControlConfig();

	char getKey(Command command) const { return keys[static_cast<int>(command)]; }
	Command getCommand(char key) const;
	void setDefault();
	bool loadFromFile(const std::string& path, std::string& errorText);
	std::string getHelp() const;

private:
	bool fail(std::string& errorText, const std::string& text);

	char keys[COMMANDS_COUNT];
};

#endif