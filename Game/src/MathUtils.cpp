#include "MathUtils.h"

int MathUtils::limitValue(int value, int maxValue){
	if (value < 0){
		return 0;
	}
	if (value > maxValue){
		return maxValue;
	}
	return value;
}

int MathUtils::cellDistance(int x1, int y1, int x2, int y2){
	int dx = x1 - x2;
	if (dx < 0){
		dx = -dx;
	}

	int dy = y1 - y2;
	if (dy < 0){
		dy = -dy;
	}

	if (dx > dy){
		return dx;
	}
	return dy;
}