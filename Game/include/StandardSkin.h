#ifndef STANDARDSKIN_H
#define STANDARDSKIN_H

#include <string>
#include "SkinTable.h"

class StandardSkin{
public:
	bool load(SkinTable& table, std::string& errorText);
};

#endif