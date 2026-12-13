#include "Cell.h"

Cell::Cell(){
	isPassable = true;
	costToReach = DEFAULT_COST_TO_REACH;
	statusCount = 0;
}

Cell::Cell(bool newIsPassable){
	isPassable = newIsPassable;
	costToReach = DEFAULT_COST_TO_REACH;
	statusCount = 0;
}

bool Cell::addStatusType(StatusType type){
	if (statusCount >= MAX_CELL_STATUSES){
		return false;
	}

	statusTypes[statusCount] = type;
	statusCount += 1;
	return true;
}

void Cell::removeStatusAt(int index){
	if (index < 0 || index >= statusCount){
		return;
	}

	int i = index;
	while (i < statusCount - 1){
		statusTypes[i] = statusTypes[i + 1];
		i += 1;
	}
	statusCount -= 1;
}