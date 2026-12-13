#include "FixedLevels.h"
#include "Level.h"
#include "Robot.h"
#include "RobotFactory.h"
#include "AbilityFactory.h"
#include "Const.h"
#include <fstream>
#include <sstream>

FixedLevels::FixedLevels(const LevelTools& newTools){
	tools = newTools;
	levelCount = 0;
}

bool FixedLevels::failPrepare(std::string& errorText, const std::string& text){
	errorText = text;
	blocks.clear();
	levelCount = 0;
	return false;
}

Level* FixedLevels::fail(Level* level, std::string& errorText, const std::string& text){
	delete level;
	errorText = text;
	return nullptr;
}

static int findName(const std::string names[], int count, const std::string& word){
	int i = 0;
	while (i < count){
		if (names[i] == word){
			return i;
		}
		i += 1;
	}
	return NOT_FOUND;
}

bool FixedLevels::prepare(std::string& errorText){
	blocks.clear();
	levelCount = 0;

	std::ifstream file(LEVELS_FILE);
	if (file.is_open() == false){
		return failPrepare(errorText, "file " + LEVELS_FILE + " not found");
	}

	std::string line;
	bool inside = false;
	std::vector<std::string> current;

	while (std::getline(file, line)){
		std::istringstream parts(line);
		std::string word;
		parts >> word;

		if (word == "LEVEL"){
			if (inside){
				return failPrepare(errorText, "LEVEL inside another LEVEL");
			}
			inside = true;
			current.clear();
		}
		else if (word == "END"){
			if (inside == false){
				return failPrepare(errorText, "END without LEVEL");
			}
			blocks.push_back(current);
			inside = false;
		}
		else if (inside){
			current.push_back(line);
		}
		else if (word.empty() == false && word[0] != '#'){
			return failPrepare(errorText, "line outside LEVEL: " + line);
		}
	}

	if (inside){
		return failPrepare(errorText, "LEVEL without END");
	}
	if (blocks.empty()){
		return failPrepare(errorText, "no levels in file");
	}
	levelCount = static_cast<int>(blocks.size());

	Robot dummyPlayer(PLAYER_HEALTH, PLAYER_ENERGY, PLAYER_EXP_TO_RANK, PLAYER_ATTACK, RobotType::FRIEND);
	int i = 0;
	while (i < levelCount){
		std::string text;
		Level* test = buildLevel(blocks[i], &dummyPlayer, text);
		if (test == nullptr){
			return failPrepare(errorText, "level " + std::to_string(i + 1) + ": " + text);
		}
		delete test;
		i += 1;
	}
	return true;
}

Level* FixedLevels::generate(int number, Robot* player, std::string& errorText){
	if (hasLevel(number) == false){
		errorText = "no level " + std::to_string(number);
		return nullptr;
	}
	return buildLevel(blocks[number - 1], player, errorText);
}

Level* FixedLevels::buildLevel(const std::vector<std::string>& lines, Robot* player, std::string& errorText){
	Level* level = nullptr;
	bool hasPlayer = false;
	int enemyCount = 0;

	int n = 0;
	while (n < static_cast<int>(lines.size())){
		const std::string& line = lines[n];
		n += 1;

		std::istringstream parts(line);
		std::string word;
		if (!(parts >> word) || word[0] == '#'){
			continue;
		}

		if (word == "SIZE"){
			int width = 0;
			int height = 0;
			if (level != nullptr || !(parts >> width >> height)){
				return fail(level, errorText, "bad line: " + line);
			}
			if (width < MIN_FIELD_SIZE || width > MAX_FIELD_SIZE || height < MIN_FIELD_SIZE || height > MAX_FIELD_SIZE){
				return fail(level, errorText, "field size is out of range: " + line);
			}

			level = new Level(width, height);
			level->getField()->setStatusFactory(tools.statusFactory);
			level->getField()->setRandomGenerator(tools.randomGenerator);
			level->getFactory()->setAbilityFactory(tools.abilityFactory);
			level->getFactory()->setPosition(FACTORY_OFF_FIELD, FACTORY_OFF_FIELD);
			continue;
		}

		if (level == nullptr){
			return fail(level, errorText, "SIZE must be the first line");
		}
		Field* field = level->getField();

		int x = 0;
		int y = 0;

		if (word == "PLAYER"){
			if (hasPlayer || !(parts >> x >> y) || field->isInside(x, y) == false || field->isPassable(x, y) == false){
				return fail(level, errorText, "bad line: " + line);
			}
			level->addRobot(player, x, y);
			hasPlayer = true;
		}
		else if (word == "WALL"){
			if (!(parts >> x >> y) || field->isInside(x, y) == false || level->findRobotAt(x, y) != nullptr){
				return fail(level, errorText, "bad line: " + line);
				}
			field->setPassable(x, y, false);
		}
		else if (word == "COST"){
			int cost = 0;
			if (!(parts >> x >> y >> cost) || field->isInside(x, y) == false || cost < 1){
				return fail(level, errorText, "bad line: " + line);
			}
			field->setCostToReach(x, y, cost);
		}
		else if (word == "STATUS"){
			std::string name;
			if (!(parts >> x >> y >> name) || field->isInside(x, y) == false || field->isPassable(x, y) == false){
				return fail(level, errorText, "bad line: " + line);
			}
			int index = findName(STATUS_NAMES, STATUS_TYPES_COUNT, name);
			if (index == NOT_FOUND){
				return fail(level, errorText, "unknown status: " + line);
			}
			if (field->addCellStatus(x, y, static_cast<StatusType>(index)) == false){
				return fail(level, errorText, "a cell can have only " + std::to_string(MAX_CELL_STATUSES) + " statuses: " + line);
			}
		}
		else if (word == "FRIEND"){
			if (hasPlayer == false || !(parts >> x >> y) || level->isCellFree(x, y) == false){
				return fail(level, errorText, "bad line: " + line);
			}
			level->addOwnedRobot(new Robot(FRIEND_HEALTH, FRIEND_ENERGY, FRIEND_EXP_TO_RANK, FRIEND_ATTACK, RobotType::FRIEND), x, y);
		}
		else if (word == "ENEMY"){
			int rank = 0;
			std::string abilityName;
			if (hasPlayer == false || !(parts >> x >> y >> rank >> abilityName) || level->isCellFree(x, y) == false){
				return fail(level, errorText, "bad line: " + line);
			}
			if (rank < 1 || rank > MAX_FILE_RANK){
				return fail(level, errorText, "enemy rank is out of range: " + line);
			}
			if (abilityName != "HEAL" && abilityName != "TELEPORT" && abilityName != "RANDOM"){
				return fail(level, errorText, "enemy ability must be HEAL, TELEPORT or RANDOM: " + line);
			}

			Robot* enemy = new Robot(ENEMY_HEALTH, ENEMY_ENERGY, ENEMY_EXP_TO_RANK, ENEMY_ATTACK, RobotType::ENEMY);
			enemy->raiseRank(rank - 1);
			if (abilityName == "HEAL"){
				enemy->addAbility(tools.abilityFactory->create(AbilityType::HEAL));
			}
			else if (abilityName == "TELEPORT"){
				enemy->addAbility(tools.abilityFactory->create(AbilityType::TELEPORT));
			}
			else{
				enemy->addAbility(tools.abilityFactory->createRandomForEnemy());
			}
			level->addOwnedRobot(enemy, x, y);
			enemyCount += 1;
		}
		else if (word == "FACTORY"){
			int interval = 0;
			if (!(parts >> x >> y >> interval) || interval < 1){
				return fail(level, errorText, "bad line: " + line);
			}
			if (field->isInside(x, y) == false || field->isInside(x + FACTORY_SIZE - 1, y + FACTORY_SIZE - 1) == false){
				return fail(level, errorText, "factory does not fit into the field: " + line);
			}
			level->getFactory()->setPosition(x, y);
			level->getFactory()->setspawnEnemies(interval);
		}
		else{
			return fail(level, errorText, "unknown line: " + line);
		}
	}

	if (level == nullptr){
		return fail(level, errorText, "empty level");
	}
	if (hasPlayer == false){
		return fail(level, errorText, "PLAYER line is missing");
	}
	if (enemyCount == 0){
		return fail(level, errorText, "the level has no enemies");
	}

	int i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);
		if (level->getFactory()->takenCell(robot->getX(), robot->getY())){
			return fail(level, errorText, "a robot stands inside the factory");
		}
		i += 1;
	}

	return level;
}