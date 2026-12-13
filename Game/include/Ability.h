#ifndef ABILITY_H
#define ABILITY_H

#include <string>
#include "AbilityType.h"

class Robot;
class Level;

class Ability{
public:
	virtual ~Ability() = 0;

	virtual AbilityType getType() = 0;
	virtual int getEnergyCost() = 0; 
	virtual bool needsCell() = 0;             
	
	virtual bool use(Robot& user, Level* level) = 0;

	virtual bool use(Robot& user, Level* level, int cellX, int cellY){
		(void)cellX; (void)cellY;
		return use(user, level);
	}

	virtual void upgrade() = 0;   
	virtual int getUpgrades() = 0;
	virtual std::string getInfo() = 0;  
};

#endif