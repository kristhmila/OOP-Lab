#include "RandomLevelBuilder.h"
#include "Level.h"
#include "RobotFactory.h"
#include "RandomGenerator.h"
#include "AbilityFactory.h"
#include "MathUtils.h"
#include "Const.h"

RandomLevelBuilder::RandomLevelBuilder(const LevelTools& newTools){
	tools = newTools;
}

int RandomLevelBuilder::getFieldSize(int levelNumber){
	int size = FIELD_WIDTH + (levelNumber - 1) / RANDOM_SIZE_GROWTH_LEVELS;
	if (size > RANDOM_MAX_FIELD_SIZE){
		size = RANDOM_MAX_FIELD_SIZE;
	}
	return size;
}

int RandomLevelBuilder::getStatusExtra(int levelNumber){
	int extra = (levelNumber - 1) * LEVEL_STATUS_STEP;
	if (extra > LEVEL_STATUS_MAX_EXTRA){
		extra = LEVEL_STATUS_MAX_EXTRA;
	}
	return extra;
}

bool RandomLevelBuilder::isFieldConnected(Level* level){
	Field* field = level->getField();
	RobotFactory* factory = level->getFactory();
	int width = field->getWidth();
	int height = field->getHeight();

	bool seen[MAX_FIELD_SIZE * MAX_FIELD_SIZE];
	int queue[MAX_FIELD_SIZE * MAX_FIELD_SIZE];
	const int moveX[4] = { 1, -1, 0, 0 };
	const int moveY[4] = { 0, 0, 1, -1 };

	int openCells = 0;
	int y = 0;
	while (y < height){
		int x = 0;
		while (x < width){
			seen[y * width + x] = false;
			if (field->isPassable(x, y) && factory->takenCell(x, y) == false){
				openCells += 1;
			}
			x += 1;
		}
		y += 1;
	}

	int head = 0;
	int tail = 0;
	int start = PLAYER_START_Y * width + PLAYER_START_X;
	queue[tail] = start;
	tail += 1;
	seen[start] = true;

	while (head < tail){
		int current = queue[head];
		head += 1;
		int cx = current % width;
		int cy = current / width;

		int d = 0;
		while (d < 4){
			int nx = cx + moveX[d];
			int ny = cy + moveY[d];
			if (field->isInside(nx, ny) && field->isPassable(nx, ny) && factory->takenCell(nx, ny) == false && seen[ny * width + nx] == false){
				seen[ny * width + nx] = true;
				queue[tail] = ny * width + nx;
				tail += 1;
			}
			d += 1;
		}
	}

	return tail == openCells;
}

void RandomLevelBuilder::placeFactory(Level* level, int levelNumber){
	Field* field = level->getField();

	int x = tools.randomGenerator->getInt(2, field->getWidth() - FACTORY_SIZE);
	int y = tools.randomGenerator->getInt(2, field->getHeight() - FACTORY_SIZE);

	int interval = FACTORY_START_INTERVAL - (levelNumber - 1);
	if (interval < RANDOM_FACTORY_MIN_INTERVAL){
		interval = RANDOM_FACTORY_MIN_INTERVAL;
	}

	level->getFactory()->setPosition(x, y);
	level->getFactory()->setspawnEnemies(interval);
}

void RandomLevelBuilder::placeWalls(Level* level, int levelNumber){
	Field* field = level->getField();
	int wallCount = RANDOM_WALLS_BASE + (levelNumber - 1) / RANDOM_WALLS_GROWTH_LEVELS;

	int placed = 0;
	int attempts = 0;
	while (placed < wallCount && attempts < RANDOM_PLACE_ATTEMPTS){
		attempts += 1;

		int x = tools.randomGenerator->getInt(0, field->getWidth() - 1);
		int y = tools.randomGenerator->getInt(0, field->getHeight() - 1);

		bool isStart = (x == PLAYER_START_X && y == PLAYER_START_Y);
		if (isStart || level->getFactory()->takenCell(x, y) || field->isPassable(x, y) == false){
			continue;
		}

		field->setPassable(x, y, false);
		if (isFieldConnected(level)){
			placed += 1;
		}
		else{
			field->setPassable(x, y, true);
		}
	}
}

void RandomLevelBuilder::placeExpensiveCells(Level* level){
	Field* field = level->getField();

	int placed = 0;
	int attempts = 0;
	while (placed < RANDOM_EXPENSIVE_CELLS && attempts < RANDOM_PLACE_ATTEMPTS){
		attempts += 1;

		int x = tools.randomGenerator->getInt(0, field->getWidth() - 1);
		int y = tools.randomGenerator->getInt(0, field->getHeight() - 1);

		if (level->isCellFree(x, y) && field->getCostToReach(x, y) == DEFAULT_COST_TO_REACH){
			field->setCostToReach(x, y, RANDOM_EXPENSIVE_COST);
			placed += 1;
		}
	}
}

bool RandomLevelBuilder::findFreeCell(Level* level, int minDistance, int& foundX, int& foundY){
	Field* field = level->getField();

	int attempt = 0;
	while (attempt < RANDOM_PLACE_ATTEMPTS){
		int x = tools.randomGenerator->getInt(0, field->getWidth() - 1);
		int y = tools.randomGenerator->getInt(0, field->getHeight() - 1);

		if (level->isCellFree(x, y) && MathUtils::cellDistance(x, y, PLAYER_START_X, PLAYER_START_Y) >= minDistance){
			foundX = x;
			foundY = y;
			return true;
		}
		attempt += 1;
	}

	int y = 0;
	while (y < field->getHeight()){
		int x = 0;
		while (x < field->getWidth()){
			if (level->isCellFree(x, y)){
				foundX = x;
				foundY = y;
				return true;
			}
			x += 1;
		}
		y += 1;
	}
	return false;
}

void RandomLevelBuilder::placeEnemies(Level* level, int levelNumber){
	int count = RANDOM_ENEMIES_BASE + (levelNumber - 1) / RANDOM_ENEMIES_GROWTH_LEVELS;
	if (count > RANDOM_MAX_ENEMIES){
		count = RANDOM_MAX_ENEMIES;
	}

	int i = 0;
	while (i < count){
		int x = 0;
		int y = 0;
		if (findFreeCell(level, RANDOM_MIN_ENEMY_DISTANCE, x, y) == false){
			break;
		}

		Robot* enemy = new Robot(ENEMY_HEALTH, ENEMY_ENERGY, ENEMY_EXP_TO_RANK, ENEMY_ATTACK, RobotType::ENEMY);
		enemy->raiseRank(levelNumber - 1);
		enemy->addAbility(tools.abilityFactory->createRandomForEnemy());
		level->addOwnedRobot(enemy, x, y);

		i += 1;
	}
}

void RandomLevelBuilder::placeFriend(Level* level){
	int x = 0;
	int y = 0;
	if (findFreeCell(level, 1, x, y) == false){
		return;
	}

	Robot* friendBot = new Robot(FRIEND_HEALTH, FRIEND_ENERGY, FRIEND_EXP_TO_RANK, FRIEND_ATTACK, RobotType::FRIEND);
	level->addOwnedRobot(friendBot, x, y);
}

Level* RandomLevelBuilder::build(int levelNumber, Robot* player){
	int size = getFieldSize(levelNumber);
	Level* level = new Level(size, size);

	level->getField()->setStatusFactory(tools.statusFactory);
	level->getField()->setRandomGenerator(tools.randomGenerator);
	level->getFactory()->setAbilityFactory(tools.abilityFactory);

	level->addRobot(player, PLAYER_START_X, PLAYER_START_Y);

	placeFactory(level, levelNumber);
	placeWalls(level, levelNumber);
	placeExpensiveCells(level);
	level->getField()->generateStatuses(getStatusExtra(levelNumber));

	placeEnemies(level, levelNumber);
	placeFriend(level);

	return level;
}