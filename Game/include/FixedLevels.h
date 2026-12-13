#ifndef FIXEDLEVELS_H
#define FIXEDLEVELS_H

#include <string>
#include <vector>
#include "LevelTools.h"

class Level;
class Robot;

class FixedLevels{
public:
	FixedLevels(const LevelTools& newTools);

	bool prepare(std::string& errorText);
	bool hasLevel(int number) { return number >= 1 && number <= levelCount; }
	int getLevelCount() { return levelCount; }
	Level* generate(int number, Robot* player, std::string& errorText);

private:
	bool failPrepare(std::string& errorText, const std::string& text);
	Level* fail(Level* level, std::string& errorText, const std::string& text);
	Level* buildLevel(const std::vector<std::string>& lines, Robot* player, std::string& errorText);

	LevelTools tools;
	std::vector<std::vector<std::string> > blocks;
	int levelCount;
};

#endif