#include "InfiniteLevels.h"

InfiniteLevels::InfiniteLevels(const LevelTools& tools) : builder(tools){
}

bool InfiniteLevels::prepare(std::string& errorText){
	return true;
}

bool InfiniteLevels::hasLevel(int number){
	return number >= 1;
}

Level* InfiniteLevels::generate(int number, Robot* player, std::string& errorText){
	return builder.build(number, player);
}