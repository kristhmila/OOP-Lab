#ifndef CELL_H
#define CELL_H

#include "StatusType.h"
#include "Const.h"

class Cell{
public:
	Cell();
	Cell(bool newIsPassable);

	bool getIsPassable() const{ return isPassable; }
	void setPassable(bool value) { isPassable = value; }
	int getCostToReach() const{ return costToReach; }
	void setCostToReach(int cost) { costToReach = cost; }
	int getStatusCount() const{ return statusCount; }
	StatusType getStatusType(int index) const{ return statusTypes[index]; }

	bool addStatusType(StatusType type); 
	void removeStatusAt(int index);

private:
	bool isPassable; 
	int costToReach;
	StatusType statusTypes[MAX_CELL_STATUSES];
	int statusCount;
};

#endif