#include "SaveSystem.h"
#include "Level.h"
#include "Robot.h"
#include "RobotFactory.h"
#include "AbilityFactory.h"
#include "StatusFactory.h"
#include "Const.h"
#include <fstream>
#include <cstdio>

static int findIndex(const std::string names[], int count, const std::string& word){
	int i = 0;
	while (i < count){
		if (names[i] == word){
			return i;
		}
		i += 1;
	}
	return NOT_FOUND;
}

static bool readInt(std::istream& in, int& value, int minValue, int maxValue){
	if (!(in >> value)){
		return false;
	}
	return value >= minValue && value <= maxValue;
}

bool SaveSystem::fail(std::string& errorText, const std::string& text){
	errorText = text;
	return false;
}

void SaveSystem::writeRobot(std::ostream& out, Robot* robot){
	out << "ROBOT " << ROBOT_TYPE_NAMES[static_cast<int>(robot->getType())] << " "
		<< robot->getX() << " " << robot->getY() << " "
		<< robot->currentHealth() << " " << robot->getMaxHealth() << " "
		<< robot->currentEnergy() << " " << robot->getMaxEnergy() << " "
		<< robot->getExperience() << " " << robot->getExperienceToRankUp() << " "
		<< robot->getAttackPower() << " " << robot->getRank() << " "
		<< robot->getSpeed() << " " << robot->getRankRewards() << " "
		<< robot->getAbilityCount() << " " << robot->getStatusCount() << "\n";

	int i = 0;
	while (i < robot->getAbilityCount()){
		Ability* ability = robot->getAbility(i);
		out << "ABILITY " << ABILITY_NAMES[static_cast<int>(ability->getType())] << " " << ability->getUpgrades() << "\n";
		i += 1;
	}

	i = 0;
	while (i < robot->getStatusCount()){
		Status* status = robot->getStatus(i);
		out << "STATUS " << STATUS_NAMES[static_cast<int>(status->getType())] << " " << status->getValue() << " " << (robot->isStatusNew(i) ? 1 : 0) << "\n";
		i += 1;
	}
}

bool SaveSystem::save(const std::string& path, int levelNumber, Level* level, std::string& errorText){
	std::string tempPath = path + ".tmp";
	std::ofstream out(tempPath);
	if (out.is_open() == false){
		return fail(errorText, "cannot create file " + tempPath);
	}

	Field* field = level->getField();
	RobotFactory* factory = level->getFactory();

	out << SAVE_HEADER << " " << SAVE_VERSION << "\n";
	out << "LEVEL_NUMBER " << levelNumber << "\n";
	out << "FIELD " << field->getWidth() << " " << field->getHeight() << "\n";

	int y = 0;
	while (y < field->getHeight()){
		int x = 0;
		while (x < field->getWidth()){
			out << "CELL " << (field->isPassable(x, y) ? 1 : 0) << " " << field->getCostToReach(x, y) << " " << field->getCellStatusCount(x, y);

			int k = 0;
			while (k < field->getCellStatusCount(x, y)){
				out << " " << STATUS_NAMES[static_cast<int>(field->getCellStatusType(x, y, k))];
				k += 1;
			}
			out << "\n";
			x += 1;
		}
		y += 1;
	}

	out << "FACTORY " << factory->getX() << " " << factory->getY() << " " << factory->getInterval() << " " << factory->getCountSteps() << "\n";
	out << "ROBOTS " << level->countRobot() << "\n";

	int i = 0;
	while (i < level->countRobot()){
		writeRobot(out, level->getRobot(i));
		i += 1;
	}
	out << "END\n";

	out.close();
	if (out.fail()){
		std::remove(tempPath.c_str());
		return fail(errorText, "cannot write the save file");
	}

	if (std::rename(tempPath.c_str(), path.c_str()) != 0){
		std::remove(tempPath.c_str());
		return fail(errorText, "cannot replace the file " + path);
	}
	return true;
}

Robot* SaveSystem::readRobot(std::istream& in, const LevelTools& tools, Level* level, std::string& errorText){
	std::string word;
	std::string typeName;

	if (!(in >> word) || word != "ROBOT" || !(in >> typeName)){
		fail(errorText, "bad robot data");
		return nullptr;
	}

	int typeIndex = findIndex(ROBOT_TYPE_NAMES, 2, typeName);
	if (typeIndex == NOT_FOUND){
		fail(errorText, "unknown robot type " + typeName);
		return nullptr;
	}

	int x = 0;
	int y = 0;
	int health = 0;
	int maxHealth = 0;
	int energy = 0;
	int maxEnergy = 0;
	int experience = 0;
	int expToRank = 0;
	int attack = 0;
	int rank = 0;
	int speed = 0;
	int rewards = 0;
	int abilityCount = 0;
	int statusCount = 0;

	bool numbersOk = readInt(in, x, 0, MAX_FIELD_SIZE) && readInt(in, y, 0, MAX_FIELD_SIZE)
		&& readInt(in, health, 0, MAX_STAT_VALUE) && readInt(in, maxHealth, 1, MAX_STAT_VALUE)
		&& readInt(in, energy, 0, MAX_STAT_VALUE) && readInt(in, maxEnergy, 1, MAX_STAT_VALUE)
		&& readInt(in, experience, 0, MAX_STAT_VALUE) && readInt(in, expToRank, 1, MAX_STAT_VALUE)
		&& readInt(in, attack, 0, MAX_STAT_VALUE) && readInt(in, rank, 1, MAX_STAT_VALUE)
		&& readInt(in, speed, 1, MAX_STAT_VALUE) && readInt(in, rewards, 0, MAX_STAT_VALUE)
		&& readInt(in, abilityCount, 0, MAX_ABILITIES) && readInt(in, statusCount, 0, MAX_STATUSES);
	if (numbersOk == false){
		fail(errorText, "bad number in robot data");
		return nullptr;
	}

	if (health > maxHealth || energy > maxEnergy || experience >= expToRank){
		fail(errorText, "inconsistent robot characteristics");
		return nullptr;
	}

	Field* field = level->getField();
	if (field->isInside(x, y) == false || field->isPassable(x, y) == false || level->getFactory()->takenCell(x, y)){
		fail(errorText, "a robot stands in a wrong cell");
		return nullptr;
	}
	if (health > 0 && level->findRobotAt(x, y) != nullptr){
		fail(errorText, "two robots stand in one cell");
		return nullptr;
	}

	Robot* robot = new Robot(maxHealth, maxEnergy, expToRank, attack, static_cast<RobotType>(typeIndex));
	robot->restoreStats(health, maxHealth, energy, maxEnergy, experience, expToRank, attack, rank, speed, rewards);
	robot->setPosition(x, y);

	int i = 0;
	while (i < abilityCount){
		std::string name;
		int upgrades = 0;
		if (!(in >> word) || word != "ABILITY" || !(in >> name) || readInt(in, upgrades, 0, MAX_UPGRADES) == false){
			delete robot;
			fail(errorText, "bad ability data");
			return nullptr;
		}

		int index = findIndex(ABILITY_NAMES, ABILITY_TYPES_COUNT, name);
		if (index == NOT_FOUND || robot->hasAbility(static_cast<AbilityType>(index))){
			delete robot;
			fail(errorText, "unknown or repeated ability " + name);
			return nullptr;
		}

		Ability* ability = tools.abilityFactory->create(static_cast<AbilityType>(index));
		int u = 0;
		while (u < upgrades){
			ability->upgrade();
			u += 1;
		}
		robot->addAbility(ability);
		i += 1;
	}

	i = 0;
	while (i < statusCount){
		std::string name;
		int value = 0;
		int isNew = 0;
		if (!(in >> word) || word != "STATUS" || !(in >> name) || readInt(in, value, 1, MAX_STAT_VALUE) == false || readInt(in, isNew, 0, 1) == false){
			delete robot;
			fail(errorText, "bad status data");
			return nullptr;
		}

		int index = findIndex(STATUS_NAMES, STATUS_TYPES_COUNT, name);
		bool repeated = false;
		if (index != NOT_FOUND){
			int k = 0;
			while (k < robot->getStatusCount()){
				if (static_cast<int>(robot->getStatus(k)->getType()) == index){
					repeated = true;
				}
				k += 1;
			}
		}
		if (index == NOT_FOUND || repeated){
			delete robot;
			fail(errorText, "unknown or repeated status " + name);
			return nullptr;
		}

		robot->addStatus(tools.statusFactory->create(static_cast<StatusType>(index), value));
		robot->setStatusNew(robot->getStatusCount() - 1, isNew == 1);
		i += 1;
	}

	return robot;
}

bool SaveSystem::readAll(std::istream& in, const LevelTools& tools, int& number, Robot*& player, Level*& level, std::string& errorText){
	std::string word;
	int version = 0;

	if (!(in >> word) || word != SAVE_HEADER || !(in >> version) || version != SAVE_VERSION){
		return fail(errorText, "this is not a save file or its version is wrong");
	}

	if (!(in >> word) || word != "LEVEL_NUMBER" || readInt(in, number, 1, MAX_LEVEL_NUMBER) == false){
		return fail(errorText, "bad level number");
	}

	int width = 0;
	int height = 0;
	if (!(in >> word) || word != "FIELD" || readInt(in, width, MIN_FIELD_SIZE, MAX_FIELD_SIZE) == false || readInt(in, height, MIN_FIELD_SIZE, MAX_FIELD_SIZE) == false){
		return fail(errorText, "bad field size");
	}

	level = new Level(width, height);
	Field* field = level->getField();
	field->setStatusFactory(tools.statusFactory);
	field->setRandomGenerator(tools.randomGenerator);
	level->getFactory()->setAbilityFactory(tools.abilityFactory);

	int y = 0;
	while (y < height){
		int x = 0;
		while (x < width){
			int passable = 0;
			int cost = 0;
			int count = 0;
			if (!(in >> word) || word != "CELL" || readInt(in, passable, 0, 1) == false || readInt(in, cost, 1, MAX_STAT_VALUE) == false || readInt(in, count, 0, MAX_CELL_STATUSES) == false){
				return fail(errorText, "bad cell data");
			}
			field->setPassable(x, y, passable == 1);
			field->setCostToReach(x, y, cost);

			int k = 0;
			while (k < count){
				std::string name;
				if (!(in >> name)){
					return fail(errorText, "bad cell status");
				}
				int index = findIndex(STATUS_NAMES, STATUS_TYPES_COUNT, name);
				if (index == NOT_FOUND){
					return fail(errorText, "unknown cell status " + name);
				}
				field->addCellStatus(x, y, static_cast<StatusType>(index));
				k += 1;
			}
			x += 1;
		}
		y += 1;
	}

	int factoryX = 0;
	int factoryY = 0;
	int interval = 0;
	int steps = 0;
	if (!(in >> word) || word != "FACTORY" || readInt(in, factoryX, FACTORY_OFF_FIELD, MAX_FIELD_SIZE) == false || readInt(in, factoryY, FACTORY_OFF_FIELD, MAX_FIELD_SIZE) == false
		|| readInt(in, interval, 1, MAX_STAT_VALUE) == false || readInt(in, steps, 0, MAX_STAT_VALUE) == false){
		return fail(errorText, "bad factory data");
	}

	bool factoryOff = (factoryX == FACTORY_OFF_FIELD && factoryY == FACTORY_OFF_FIELD);
	if (factoryOff == false){
		bool fits = field->isInside(factoryX, factoryY) && field->isInside(factoryX + FACTORY_SIZE - 1, factoryY + FACTORY_SIZE - 1);
		if (fits == false){
			return fail(errorText, "the factory does not fit into the field");
		}
	}
	if (steps >= interval){
		return fail(errorText, "bad factory counter");
	}
	level->getFactory()->setPosition(factoryX, factoryY);
	level->getFactory()->setspawnEnemies(interval);
	level->getFactory()->setCountSteps(steps);

	int robotCount = 0;
	if (!(in >> word) || word != "ROBOTS" || readInt(in, robotCount, 1, MAX_ROBOTS) == false){
		return fail(errorText, "bad robot count");
	}

	int i = 0;
	while (i < robotCount){
		Robot* robot = readRobot(in, tools, level, errorText);
		if (robot == nullptr){
			return false;
		}

		if (i == 0){
			if (robot->getType() != RobotType::FRIEND || robot->isAlive() == false || robot->getAbilityCount() == 0){
				delete robot;
				return fail(errorText, "the first robot must be a living player with an ability");
			}
			player = robot;
			level->addRobot(robot, robot->getX(), robot->getY());
		}
		else{
			level->addOwnedRobot(robot, robot->getX(), robot->getY());
		}
		i += 1;
	}

	bool hasEnemy = false;
	i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);
		if (robot->getType() == RobotType::ENEMY && robot->isAlive()){
			hasEnemy = true;
		}
		i += 1;
	}
	if (hasEnemy == false){
		return fail(errorText, "the level has no living enemies");
	}

	if (!(in >> word) || word != "END"){
		return fail(errorText, "the save file is incomplete");
	}
	if (in >> word){
		return fail(errorText, "unexpected data after END");
	}
	return true;
}

bool SaveSystem::load(const std::string& path, const LevelTools& tools, int& levelNumber, Robot*& player, Level*& level, std::string& errorText){
	std::ifstream in(path);
	if (in.is_open() == false){
		return fail(errorText, "save file " + path + " not found");
	}

	int number = 0;
	Robot* newPlayer = nullptr;
	Level* newLevel = nullptr;

	if (readAll(in, tools, number, newPlayer, newLevel, errorText) == false){
		delete newLevel;
		delete newPlayer;
		return false;
	}

	levelNumber = number;
	player = newPlayer;
	level = newLevel;
	return true;
}