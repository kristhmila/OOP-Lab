#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include <string>
#include <istream>
#include <ostream>
#include "LevelTools.h"

class Level;
class Robot;

class SaveSystem{
public:
	bool save(const std::string& path, int levelNumber, Level* level, std::string& errorText);
	bool load(const std::string& path, const LevelTools& tools, int& levelNumber, Robot*& player, Level*& level, std::string& errorText);

private:
	bool fail(std::string& errorText, const std::string& text);
	void writeRobot(std::ostream& out, Robot* robot);
	bool readAll(std::istream& in, const LevelTools& tools, int& number, Robot*& player, Level*& level, std::string& errorText);
	Robot* readRobot(std::istream& in, const LevelTools& tools, Level* level, std::string& errorText);
};

#endif