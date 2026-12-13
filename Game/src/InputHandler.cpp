#include "InputHandler.h"
#include "Const.h"
#include <iostream>
#include <limits>
#include <termios.h>
#include <unistd.h>

char InputHandler::readKey(){
	termios oldSettings;

	if (tcgetattr(STDIN_FILENO, &oldSettings) != 0){
		char key = 0;
		std::cin >> key;
		return key;
	}

	termios newSettings = oldSettings;
	newSettings.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);

	char key = 0;
	if (read(STDIN_FILENO, &key, 1) <= 0){
		key = 0;
	}

	tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
	return key;
}

Command InputHandler::readCommand(){
	return controls.getCommand(readKey());
}

bool InputHandler::readNumber(int& value){
	std::cin >> value;

	if (std::cin.fail()){
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return false;
	}
	return true;
}

bool InputHandler::readMenuChoice(MenuChoice& choice){
	int number = 0;
	if (readNumber(number) == false || number < 1 || number > MENU_CHOICES_COUNT){
		return false;
	}
	choice = static_cast<MenuChoice>(number - 1);
	return true;
}

bool InputHandler::readAbilityChoice(AbilityType& type){
	int number = 0;
	if (readNumber(number) == false || number < 1 || number > ABILITY_TYPES_COUNT){
		return false;
	}
	type = static_cast<AbilityType>(number - 1);
	return true;
}

bool InputHandler::readCell(int& cellX, int& cellY){
	return readNumber(cellX) && readNumber(cellY);
}

bool InputHandler::loadControls(const std::string& path, std::string& errorText){
	return controls.loadFromFile(path, errorText);
}