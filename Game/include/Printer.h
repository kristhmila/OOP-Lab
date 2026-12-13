#ifndef PRINTER_H
#define PRINTER_H

#include <string>
#include "Level.h"
#include "RobotFactory.h"
#include "AbilityResult.h"
#include "VisualizationMode.h"
#include "GameEvent.h"
#include "SkinTable.h"
#include "DisplayKind.h"

class Printer{
public:
	Printer(const SkinTable* newSkin);

	void switchMode();
	void renderField(Level* level, int playerIndex, RobotFactory* factory);
	void printPrompt(const std::string& help);
	void printControlsNotice(const std::string& text);
	void printNewLine();
	void printUnknownCommand();
	void printNotEnoughEnergy();
	void printMoveBlocked();
	void printCellPrompt();
	void printInvalidInput();
	void printAbilityMenu();
	void printRankUpMenu(Robot* player);
	void printAbilityResult(AbilityResult result);
	void printLevelStart(int levelNumber);
	void printLevelComplete(int levelNumber);
	void printGameWon(int levelsPassed);
	void printGameOver(int levelsPassed);
	void printMenu();
	void printGoodbye();
	void showEvent(GameEvent event, const std::string& detail);
	void printSkinNotice(const std::string& text);

private:
	void printCell(Level* level, int x, int y, int playerIndex, RobotFactory* factory);
	void printSymbol(char symbol, const std::string& color);
	void printStats(const std::string& name, Robot* robot);
	void printAbilities(Robot* robot);
	void printStatuses(Robot* robot);
	std::string getModeName(VisualizationMode viewMode);
	std::string getAbilityName(AbilityType type);
	std::string getStatusName(StatusType type);
	std::string getUpgradeDescription(AbilityType type);

	VisualizationMode mode;
	const SkinTable* skin;
};

#endif