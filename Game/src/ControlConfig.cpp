#include "ControlConfig.h"
#include <fstream>
#include <sstream>

ControlConfig::ControlConfig(){
	setDefault();
}

Command ControlConfig::getCommand(char key) const{
	int i = 0;
	while (i < COMMANDS_COUNT){
		if (keys[i] == key){
			return static_cast<Command>(i);
		}
		i += 1;
	}
	return Command::NONE;
}

void ControlConfig::setDefault(){
	int i = 0;
	while (i < COMMANDS_COUNT){
		keys[i] = DEFAULT_KEYS[i];
		i += 1;
	}
}

bool ControlConfig::fail(std::string& errorText, const std::string& text){
	errorText = text;
	setDefault();
	return false;
}

bool ControlConfig::loadFromFile(const std::string& path, std::string& errorText){
	std::ifstream file(path);
	if (file.is_open() == false){
		return fail(errorText, "file " + path + " not found");
	}

	char newKeys[COMMANDS_COUNT];
	bool assigned[COMMANDS_COUNT];
	int i = 0;
	while (i < COMMANDS_COUNT){
		newKeys[i] = 0;
		assigned[i] = false;
		i += 1;
	}

	std::string line;
	while (std::getline(file, line)){
		std::istringstream parts(line);
		std::string name;
		std::string keyText;

		if (!(parts >> name) || name[0] == '#'){
			continue;
		}
		if (!(parts >> keyText) || keyText.size() != 1){
			return fail(errorText, "bad line: " + line);
		}
		char key = keyText[0];

		int index = NOT_FOUND;
		i = 0;
		while (i < COMMANDS_COUNT){
			if (COMMAND_NAMES[i] == name){
				index = i;
			}
			i += 1;
		}
		if (index == NOT_FOUND){
			return fail(errorText, "unknown command " + name);
		}

		if (assigned[index]){
			if (newKeys[index] != key){
				return fail(errorText, "command " + name + " has different keys");
			}
			continue;
		}

		i = 0;
		while (i < COMMANDS_COUNT){
			if (assigned[i] && newKeys[i] == key){
				return fail(errorText, std::string("key '") + key + "' is used for several commands");
			}
			i += 1;
		}

		newKeys[index] = key;
		assigned[index] = true;
	}

	i = 0;
	while (i < COMMANDS_COUNT){
		if (assigned[i] == false){
			return fail(errorText, "command " + COMMAND_NAMES[i] + " has no key");
		}
		i += 1;
	}

	i = 0;
	while (i < COMMANDS_COUNT){
		keys[i] = newKeys[i];
		i += 1;
	}
	return true;
}

std::string ControlConfig::getHelp() const{
	std::string help;
	int i = 0;
	while (i < COMMANDS_COUNT){
		if (i > 0){
			help += ", ";
		}
		help += std::string(1, keys[i]) + " " + COMMAND_LABELS[i];
		i += 1;
	}
	return help;
}