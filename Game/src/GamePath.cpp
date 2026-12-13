#include "GamePath.h"
#include "Const.h"

LevelOutcome GamePath::run(GameTurn* turnManager, Printer* printer, InputHandler* input, Level* level, RobotFactory* factory){
	printer->renderField(level, PLAYER_INDEX, factory);

	bool leave = false;
	LevelOutcome leaveOutcome = LevelOutcome::TO_MENU;

	while (leave == false && turnManager->isPlayerAlive() && !turnManager->areAllEnemiesDefeated()){
		printer->printPrompt(input->getControlsHelp());
		Command command = input->readCommand();
		printer->printNewLine();

		int dx = 0;
		int dy = 0;
		int abilityIndex = NO_ABILITY;
		bool isSwitchMode = false;
		bool isCorrectCommand = true;

		switch (command){
		case Command::MOVE_UP:
			dy = -1;
			break;
		case Command::MOVE_DOWN:
			dy = 1;
			break;
		case Command::MOVE_LEFT:
			dx = -1;
			break;
		case Command::MOVE_RIGHT:
			dx = 1;
			break;
		case Command::END_TURN:
			break;
		case Command::SWITCH_VIEW:
			isSwitchMode = true;
			break;
		case Command::ABILITY_1:
			abilityIndex = 0;
			break;
		case Command::ABILITY_2:
			abilityIndex = 1;
			break;
		case Command::ABILITY_3:
			abilityIndex = 2;
			break;
		case Command::ABILITY_4:
			abilityIndex = 3;
			break;
		case Command::SAVE:
			leave = true;
			leaveOutcome = LevelOutcome::SAVE;
			break;
		case Command::LOAD:
			leave = true;
			leaveOutcome = LevelOutcome::LOAD;
			break;
		case Command::MENU:
			leave = true;
			leaveOutcome = LevelOutcome::TO_MENU;
			break;
		default:
			isCorrectCommand = false;
			break;
		}

		if (leave){
			continue;
		}

		if (isCorrectCommand == false){
			printer->printUnknownCommand();
		}
		else if (isSwitchMode){
			printer->switchMode();
			printer->renderField(level, PLAYER_INDEX, factory);
		}
		else if (abilityIndex != NO_ABILITY){
			handleAbility(abilityIndex, turnManager, printer, input);
			handleRankUp(turnManager, printer, input, level);
			printer->renderField(level, PLAYER_INDEX, factory);
		}
		else{
			InteractResult result = turnManager->runTurn(dx, dy);

			switch (result){
			case InteractResult::NOT_ENOUGH_ENERGY:
				printer->printNotEnoughEnergy();
				break;
			case InteractResult::MOVE_BLOCKED:
				printer->printMoveBlocked();
				break;
			default:
				break;
			}

			handleRankUp(turnManager, printer, input, level);
			printer->renderField(level, PLAYER_INDEX, factory);
		}
	}

	if (leave){
		return leaveOutcome;
	}
	if (turnManager->isPlayerAlive()){
		return LevelOutcome::WON;
	}
	return LevelOutcome::LOST;
}

void GamePath::handleAbility(int abilityIndex, GameTurn* turnManager, Printer* printer, InputHandler* input){
	int cellX = 0;
	int cellY = 0;

	if (turnManager->abilityNeedsCell(abilityIndex)){
		printer->printCellPrompt();
		if (input->readCell(cellX, cellY) == false){
			printer->printInvalidInput();
			return;
		}
	}

	AbilityResult result = turnManager->useAbility(abilityIndex, cellX, cellY);
	printer->printAbilityResult(result);
}
void GamePath::handleRankUp(GameTurn* turnManager, Printer* printer, InputHandler* input, Level* level){
	while (turnManager->getRankRewards() > 0 && turnManager->isPlayerAlive()){
		printer->printRankUpMenu(level->getRobot(PLAYER_INDEX));

		AbilityType choice = AbilityType::AROUND_STRIKE;
		if (input->readAbilityChoice(choice)){
			turnManager->applyRankUpChoice(choice);
		}
		else{
			printer->printUnknownCommand();
		}
	}
}