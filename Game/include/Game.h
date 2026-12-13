#ifndef GAME_H
#define GAME_H

#include <string>
#include "RandomGenerator.h"
#include "StatusFactory.h"
#include "AbilityFactory.h"
#include "InputHandler.h"
#include "SkinTable.h"
#include "StandardSkin.h"
#include "Printer.h"
#include "SaveSystem.h"
#include "Robot.h"
#include "Level.h"
#include "GameTurn.h"
#include "GamePath.h"
#include "LevelTools.h"
#include "LevelOutcome.h"
#include "MenuChoice.h"
#include "GameEvent.h"
#include "Const.h"

template <class LevelStrategy, class SkinLoader = StandardSkin>
class Game{
public:
	Game();
	~Game();

	void start();

private:
	MenuChoice askMenuChoice();
	void startNewGame();
	void endGame();
	void chooseStartAbility();
	void playLevels();
	void saveGame();
	bool tryLoad(std::string& errorText);
	void loadDuringGame();

	RandomGenerator randomGenerator;
	StatusFactory statusFactory;
	AbilityFactory abilityFactory;
	LevelStrategy strategy;
	InputHandler inputHandler;
	SkinTable skinTable;
	Printer printer;
	SaveSystem saveSystem;
	GameTurn turnManager;
	GamePath gamePath;
	Robot* player;
	Level* level;
	int levelNumber;
};

template <class LevelStrategy, class SkinLoader>
Game<LevelStrategy, SkinLoader>::Game() :
	abilityFactory(&randomGenerator, &statusFactory),
	strategy(LevelTools{ &randomGenerator, &abilityFactory, &statusFactory }),
	printer(&skinTable),
	turnManager(PLAYER_INDEX, ENERGY_RESTORE_PER_TURN)
{
	player = nullptr;
	level = nullptr;
	levelNumber = 1;
	turnManager.setAbilityFactory(&abilityFactory);
}

template <class LevelStrategy, class SkinLoader>
Game<LevelStrategy, SkinLoader>::~Game(){
	delete level;
	delete player;
}

template <class LevelStrategy, class SkinLoader>
MenuChoice Game<LevelStrategy, SkinLoader>::askMenuChoice(){
	while (true){
		printer.printMenu();

		MenuChoice choice = MenuChoice::NEW_GAME;
		if (inputHandler.readMenuChoice(choice)){
			return choice;
		}
		printer.printUnknownCommand();
	}
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::startNewGame(){
	delete player;
	player = new Robot(PLAYER_HEALTH, PLAYER_ENERGY, PLAYER_EXP_TO_RANK, PLAYER_ATTACK, RobotType::FRIEND);
	player->setSpeed(PLAYER_SPEED);
	levelNumber = 1;
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::endGame(){
	delete level;
	level = nullptr;
	delete player;
	player = nullptr;
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::chooseStartAbility(){
	bool chosen = false;

	while (chosen == false){
		printer.printAbilityMenu();

		AbilityType type = AbilityType::AROUND_STRIKE;
		if (inputHandler.readAbilityChoice(type)){
			player->addAbility(abilityFactory.create(type));
			chosen = true;
		}
		else{
			printer.printUnknownCommand();
		}
	}
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::saveGame(){
	std::string errorText;
	if (saveSystem.save(SAVE_FILE, levelNumber, level, errorText)){
		printer.showEvent(GameEvent::GAME_SAVED, SAVE_FILE);
	}
	else{
		printer.showEvent(GameEvent::SAVE_FAILED, errorText);
	}
}

template <class LevelStrategy, class SkinLoader>
bool Game<LevelStrategy, SkinLoader>::tryLoad(std::string& errorText){
	LevelTools tools = { &randomGenerator, &abilityFactory, &statusFactory };

	int newNumber = 0;
	Robot* newPlayer = nullptr;
	Level* newLevel = nullptr;

	if (saveSystem.load(SAVE_FILE, tools, newNumber, newPlayer, newLevel, errorText) == false){
		return false;
	}

	if (strategy.hasLevel(newNumber) == false){
		delete newLevel;
		delete newPlayer;
		errorText = "level " + std::to_string(newNumber) + " does not exist in this mode";
		return false;
	}

	delete level;
	delete player;
	level = newLevel;
	player = newPlayer;
	levelNumber = newNumber;
	turnManager.setLevel(level);
	return true;
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::loadDuringGame(){
	std::string errorText;
	if (tryLoad(errorText)){
		printer.showEvent(GameEvent::GAME_LOADED, std::to_string(levelNumber));
	}
	else{
		printer.showEvent(GameEvent::LOAD_FAILED, errorText);
	}
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::start(){
	std::string errorText;

	SkinLoader skinLoader;
	if (skinLoader.load(skinTable, errorText) == false){
		printer.printSkinNotice(errorText);
	}

	if (inputHandler.loadControls(CONTROLS_FILE, errorText) == false){
		printer.printControlsNotice(errorText);
	}

	if (strategy.prepare(errorText) == false){
		printer.showEvent(GameEvent::LEVEL_ERROR, errorText);
		return;
	}

	bool running = true;
	while (running){
		switch (askMenuChoice()){
		case MenuChoice::NEW_GAME:
			startNewGame();
			chooseStartAbility();
			playLevels();
			endGame();
			break;
		case MenuChoice::LOAD_GAME:
			if (tryLoad(errorText)){
				printer.showEvent(GameEvent::GAME_LOADED, std::to_string(levelNumber));
				playLevels();
				endGame();
			}
			else{
				printer.showEvent(GameEvent::LOAD_FAILED, errorText);
			}
			break;
		case MenuChoice::EXIT:
			running = false;
			break;
		}
	}

	printer.printGoodbye();
}

template <class LevelStrategy, class SkinLoader>
void Game<LevelStrategy, SkinLoader>::playLevels(){
	std::string errorText;

	while (strategy.hasLevel(levelNumber)){
		if (level == nullptr){
			level = strategy.generate(levelNumber, player, errorText);
			if (level == nullptr){
				printer.showEvent(GameEvent::LEVEL_ERROR, errorText);
				return;
			}
			printer.printLevelStart(levelNumber);
		}
		turnManager.setLevel(level);

		LevelOutcome outcome = gamePath.run(&turnManager, &printer, &inputHandler, level, level->getFactory());

		if (outcome == LevelOutcome::SAVE){
			saveGame();
			continue;
		}
		if (outcome == LevelOutcome::LOAD){
			loadDuringGame();
			continue;
		}

		delete level;
		level = nullptr;

		switch (outcome){
		case LevelOutcome::LOST:
			printer.printGameOver(levelNumber - 1);
			return;
		case LevelOutcome::TO_MENU:
			return;
		case LevelOutcome::WON:
			printer.printLevelComplete(levelNumber);
			player->prepareForNextLevel();
			levelNumber += 1;
			break;
		case LevelOutcome::SAVE:
		case LevelOutcome::LOAD:
			break;
		}
	}

	printer.printGameWon(levelNumber - 1);
}

#endif