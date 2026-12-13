#include "Field.h"
#include "Const.h"
#include "Robot.h"
#include "StatusFactory.h"
#include "RandomGenerator.h"

Field::Field(int newWidth, int newHeight){
	width = newWidth;
	if (width < MIN_FIELD_SIZE){
		width = MIN_FIELD_SIZE;
	}
	if (width > MAX_FIELD_SIZE){
		width = MAX_FIELD_SIZE;
	}

	height = newHeight;
	if (height < MIN_FIELD_SIZE){
		height = MIN_FIELD_SIZE;
	}
	if (height > MAX_FIELD_SIZE){
		height = MAX_FIELD_SIZE;
	}

	cells = new Cell[width * height];

	int i = 0;
	while (i < width * height){ 
		cells[i] = Cell(true);
		i += 1;
	}

	statusFactory = nullptr;
	randomGenerator = nullptr;
}

Field::~Field(){
	delete[] cells;
}

bool Field::isInside(int x, int y){
	if (x < 0) return false;
	if (x >= width) return false;
	if (y < 0) return false;
	if (y >= height) return false;
	return true;
}

bool Field::isPassable(int x, int y){
	return cells[y * width + x].getIsPassable();
}

void Field::setPassable(int x, int y, bool passable){ 
	cells[y * width + x].setPassable(passable);
}

int Field::getCostToReach(int x, int y){ 
	return cells[y * width + x].getCostToReach();
}

void Field::setCostToReach(int x, int y, int cost){
	cells[y * width + x].setCostToReach(cost);
}

int Field::getCellStatusCount(int x, int y){
	return cells[y * width + x].getStatusCount();
}

int Field::rollStatusCount(int extraPercent){
	int roll = randomGenerator->getInt(1, PERCENT_MAX);

	int twoLimit = CELL_CHANCE_TWO_STATUSES + extraPercent;
	int oneLimit = twoLimit + CELL_CHANCE_ONE_STATUS + extraPercent;

	if (roll <= twoLimit){
		return 2;
	}
	if (roll <= oneLimit){
		return 1;
	}
	return 0;
}

void Field::generateStatuses(int extraPercent){
	if (randomGenerator == nullptr){
		return;
	}

	int i = 0;
	while (i < width * height){
		if (cells[i].getIsPassable()){
			int count = rollStatusCount(extraPercent);

			int k = 0;
			while (k < count){
				int typeIndex = randomGenerator->getInt(0, STATUS_TYPES_COUNT - 1);
				cells[i].addStatusType(static_cast<StatusType>(typeIndex));
				k += 1;
			}
		}
		i += 1;
	}
}

bool Field::addCellStatus(int x, int y, StatusType type){
	return cells[y * width + x].addStatusType(type);
}
void Field::onRobotEnter(int x, int y, Robot& robot){  
	Cell& cell = cells[y * width + x];
	int count = cell.getStatusCount();

	if (count == 0 || statusFactory == nullptr || randomGenerator == nullptr){
		return;
	}

	int i = 0;
	while (i < count){   
		robot.addStatus(statusFactory->createDefault(cell.getStatusType(i))); 
		i +=1;
	}

	int removeIndex = randomGenerator->getInt(0, count - 1);
	cell.removeStatusAt(removeIndex);
}