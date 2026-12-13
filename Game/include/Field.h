#ifndef FIELD_H
#define FIELD_H

#include "Cell.h"

class Robot;
class StatusFactory;
class RandomGenerator;

class Field{
public:
	Field(int newWidth, int newHeight);
	~Field();

	int getWidth() const { return width; }
	int getHeight() const { return height; }
	void setStatusFactory(StatusFactory* newStatusFactory) { statusFactory = newStatusFactory; }
	void setRandomGenerator(RandomGenerator* newRandomGenerator) { randomGenerator = newRandomGenerator; }

	bool isInside(int x, int y);
	bool isPassable(int x, int y);
	void setPassable(int x, int y, bool passable);
	int getCostToReach(int x, int y);
	void setCostToReach(int x, int y, int cost);
	int getCellStatusCount(int x, int y);

	void generateStatuses(int extraPercent);
	bool addCellStatus(int x, int y, StatusType type);
	void onRobotEnter(int x, int y, Robot& robot);
	StatusType getCellStatusType(int x, int y, int index) { return cells[y * width + x].getStatusType(index); }

private:
	int rollStatusCount(int extraPercent);

	int width;
	int height;
	Cell* cells;
	StatusFactory* statusFactory;
	RandomGenerator* randomGenerator;
};

#endif