#ifndef FILESKIN_H
#define FILESKIN_H

#include <string>
#include "SkinTable.h"

class FileSkin{
public:
	bool load(SkinTable& table, std::string& errorText);

private:
	bool fail(SkinTable& table, std::string& errorText, const std::string& text);
};

#endif