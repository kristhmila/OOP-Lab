#ifndef INFINITELEVELS_H
#define INFINITELEVELS_H

#include <string>
#include "LevelTools.h"
#include "RandomLevelBuilder.h"

class InfiniteLevels{
public:
	InfiniteLevels(const LevelTools& tools);

	bool prepare(std::string& errorText);
	bool hasLevel(int number);
	Level* generate(int number, Robot* player, std::string& errorText);

private:
	RandomLevelBuilder builder;
};

#endif