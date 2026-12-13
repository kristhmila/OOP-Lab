#ifndef RANDOMLEVELS_H
#define RANDOMLEVELS_H

#include <string>
#include "LevelTools.h"
#include "RandomLevelBuilder.h"

template <int Count>
class RandomLevels{
public:
	RandomLevels(const LevelTools& tools) : builder(tools) { }

	bool prepare(std::string& errorText) { return true; }
	bool hasLevel(int number) { return number >= 1 && number <= Count; }
	int getLevelCount() { return Count; }
	Level* generate(int number, Robot* player, std::string& errorText) { return builder.build(number, player); }

private:
	RandomLevelBuilder builder;
};

#endif