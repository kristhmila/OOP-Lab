#include "RandomGenerator.h"
#include <cstdlib>
#include <ctime>

RandomGenerator::RandomGenerator(){
	srand(time(nullptr));
}

int RandomGenerator::getInt(int minValue, int maxValue){
	return minValue + rand() % (maxValue - minValue + 1);
}