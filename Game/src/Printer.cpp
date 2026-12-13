#include "Printer.h"
#include "Const.h"
#include <iostream>

Printer::Printer(const SkinTable* newSkin){
	skin = newSkin;
	mode = VisualizationMode::STANDARD;
}

void Printer::switchMode(){
	int next = (static_cast<int>(mode) + 1) % VISUALIZATION_MODES_COUNT;
	mode = static_cast<VisualizationMode>(next);
}

std::string Printer::getModeName(VisualizationMode viewMode){ 
	switch (viewMode){
	case VisualizationMode::STANDARD:
		return "Standard";
	case VisualizationMode::HIGHLIGHT_ENEMIES:
		return "Highlight enemies";
	case VisualizationMode::HIGHLIGHT_IMPASSABLE:
		return "Highlight impassable cells";
	case VisualizationMode::HIGHLIGHT_STATUS_CELLS:
		return "Highlight status cells";
	}
	return "";
}

void Printer::printSymbol(char symbol, const std::string& color){ 
	if (color.empty()){
		std::cout << symbol;
	}
	else{
		std::cout << color << symbol << COLOR_RESET;
	}
}

void Printer::printCell(Level* level, int x, int y, int playerIndex, RobotFactory* factory){
	Field* field = level->getField();
	Robot* robot = level->findRobotAt(x, y);
	DisplayKind kind = DisplayKind::FLOOR;

	if (robot != nullptr){
		if (robot == level->getRobot(playerIndex)){
			kind = DisplayKind::PLAYER;
		}
		else{
			switch (robot->getType()){
			case RobotType::ENEMY:
				kind = DisplayKind::ENEMY;
				break;
			case RobotType::FRIEND:
				kind = DisplayKind::FRIEND;
				break;
			}
		}
	}
	else if (factory->takenCell(x, y)){
		kind = DisplayKind::FACTORY;
	}
	else if (field->isPassable(x, y) == false){
		kind = DisplayKind::WALL;
	}
	else if (field->getCellStatusCount(x, y) > 0){
		kind = DisplayKind::STATUS_CELL;
	}

	SymbolStyle style = skin->getStyle(mode, kind);
	printSymbol(style.symbol, style.color);
}

void Printer::renderField(Level* level, int playerIndex, RobotFactory* factory){ 
	Field* field = level->getField();

	int y = 0;
	while (y < field->getHeight()){
		int x = 0;
		while (x < field->getWidth()){
			printCell(level, x, y, playerIndex, factory);
			x += 1;
		}
		std::cout << std::endl;
		y += 1;
	}

	int i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);

		if (i != playerIndex && robot->isAlive() == false){
			i += 1;
			continue;
		}

		if (i == playerIndex){
			printStats("Player", robot);
			printStatuses(robot);
			printAbilities(robot);
		}
		else{
			switch (robot->getType()){
			case RobotType::ENEMY:
				printStats("Enemy", robot);
				printStatuses(robot);
				printAbilities(robot);
				break;
			case RobotType::FRIEND:
				printStats("Friend", robot);
				printStatuses(robot);
				break;
			}
		}

		i += 1;
	}

	std::cout << "View: " << getModeName(mode) << std::endl;
}

void Printer::printStats(const std::string& name, Robot* robot){  
	std::cout << name << ": " << robot->currentHealth() << " HP, " << robot->currentEnergy() << " Energy, Speed: " << robot->getSpeed() << ", Rank:" << robot->getRank() << std::endl;
}

void Printer::printAbilities(Robot* robot){
	int i = 0;
	while (i < robot->getAbilityCount()){
		Ability* ability = robot->getAbility(i);
		std::cout << "  " << (i + 1) << ") " << getAbilityName(ability->getType()) << " (energy " << ability->getEnergyCost() << ", " << ability->getInfo() << ")" << std::endl;
		i += 1;
	}
}

void Printer::printStatuses(Robot* robot){
	if (robot->getStatusCount() == 0){
		return;
	}

	std::cout << "  Statuses:";

	int i = 0;
	while (i < robot->getStatusCount()){
		Status* status = robot->getStatus(i);
		std::cout << " " << getStatusName(status->getType()) << "(" << status->getValue() << ")";
		i += 1;
	}
	std::cout << std::endl;
}

std::string Printer::getAbilityName(AbilityType type){
	switch (type){
	case AbilityType::AROUND_STRIKE:
		return "Around strike";
	case AbilityType::LONG_STRIKE:
		return "Long strike";
	case AbilityType::HEAL:
		return "Heal";
	case AbilityType::TELEPORT:
		return "Teleport";
	}
	return "";
}

std::string Printer::getStatusName(StatusType type){
	switch (type){
	case StatusType::SLOW:
		return "Slow";
	case StatusType::OVERLOAD:
		return "Overload";
	case StatusType::BURN:
		return "Burn";
	case StatusType::SHIELD:
		return "Shield";
	}
	return "";
}

void Printer::printPrompt(const std::string& help){
	std::cout << "Command (" << help << "): ";
}

void Printer::printControlsNotice(const std::string& text){
	std::cout << "Controls problem: " << text << ". Default controls are used." << std::endl;
}

void Printer::printNewLine(){
	std::cout << std::endl;
}

void Printer::printUnknownCommand(){
	std::cout << "Unknown command" << std::endl;
}

void Printer::printNotEnoughEnergy(){
	std::cout << "Not enough energy to attack!" << std::endl;
}

void Printer::printMoveBlocked(){
	std::cout << "You are slowed and cannot move!" << std::endl;
}

void Printer::printCellPrompt(){
	std::cout << "Cell (x y): ";
}

void Printer::printInvalidInput(){
	std::cout << "Enter two numbers, for example: 3 4" << std::endl;
}

void Printer::printAbilityMenu(){
	std::cout << "Choose your starting ability:" << std::endl;

	int i = 0;
	while (i < ABILITY_TYPES_COUNT){
		std::cout << "  " << (i + 1) << ") " << getAbilityName(static_cast<AbilityType>(i)) << std::endl;
		i += 1;
	}
	std::cout << "Your choice: ";
}

void Printer::printRankUpMenu(Robot* player){
	std::cout << "Rank up! Choose a reward:" << std::endl;

	int i = 0;
	while (i < ABILITY_TYPES_COUNT){
		AbilityType type = static_cast<AbilityType>(i);

		if (player->hasAbility(type)){
			std::cout << "  " << (i + 1) << ") Upgrade: " << getAbilityName(type) << " (" << getUpgradeDescription(type) << ")" << std::endl;
		}
		else{
			std::cout << "  " << (i + 1) << ") Learn: " << getAbilityName(type) << std::endl;
		}
		i +=1;
	}
	std::cout << "Your choice: ";
}

std::string Printer::getUpgradeDescription(AbilityType type){
	switch (type){
	case AbilityType::AROUND_STRIKE:
		return "radius +" + std::to_string(AROUND_STRIKE_RADIUS_UPGRADE);
	case AbilityType::LONG_STRIKE:
		return "damage +" + std::to_string(LONG_STRIKE_DAMAGE_UPGRADE);
	case AbilityType::HEAL:
		return "heal +" + std::to_string(HEAL_ABILITY_UPGRADE);
	case AbilityType::TELEPORT:
		return "energy cost -" + std::to_string(TELEPORT_COST_UPGRADE);
	}
	return "";
}

void Printer::printAbilityResult(AbilityResult result){
	switch (result){
	case AbilityResult::NO_SUCH_ABILITY:
		std::cout << "No ability in this slot!" << std::endl;
		break;
	case AbilityResult::BLOCKED:
		std::cout << "Overload! The ability did not work." << std::endl;
		break;
	case AbilityResult::NOT_ENOUGH_ENERGY:
		std::cout << "Not enough energy for this ability!" << std::endl;
		break;
	case AbilityResult::INVALID_CELL:
		std::cout << "Invalid cell!" << std::endl;
		break;
	case AbilityResult::USED:
		break;
	}
}

void Printer::printLevelStart(int levelNumber){
	std::cout << std::endl << "=== Level " << levelNumber << " ===" << std::endl;
}

void Printer::printLevelComplete(int levelNumber){
	std::cout << "Level " << levelNumber << " complete! Energy is restored, statuses are removed." << std::endl;
}

void Printer::printGameWon(int levelsPassed){
	std::cout << "Victory! Levels passed: " << levelsPassed << std::endl;
}

void Printer::printGameOver(int levelsPassed){
	std::cout << "Game over. Levels passed: " << levelsPassed << std::endl;
}
void Printer::printMenu(){
	std::cout << std::endl << "=== Main menu ===" << std::endl;
	std::cout << "  1) New game" << std::endl;
	std::cout << "  2) Load game" << std::endl;
	std::cout << "  3) Exit" << std::endl;
	std::cout << "Your choice: ";
}

void Printer::printGoodbye(){
	std::cout << "Goodbye!" << std::endl;
}
void Printer::showEvent(GameEvent event, const std::string& detail){
	switch (event){
	case GameEvent::GAME_SAVED:
		std::cout << "Game saved to " << detail << std::endl;
		break;
	case GameEvent::SAVE_FAILED:
		std::cout << "Error: cannot save: " << detail << std::endl;
		break;
	case GameEvent::GAME_LOADED:
		std::cout << "Game loaded. Level " << detail << std::endl;
		break;
	case GameEvent::LOAD_FAILED:
		std::cout << "Error: cannot load: " << detail << std::endl;
		break;
	case GameEvent::LEVEL_ERROR:
		std::cout << "Error: " << detail << std::endl;
		break;
	}
}
void Printer::printSkinNotice(const std::string& text){
	std::cout << "Skin problem: " << text << ". Standard skin is used." << std::endl;
}