#ifndef AROUNDSTRIKEABILITY_H
#define AROUNDSTRIKEABILITY_H

#include <string>
#include "Ability.h"
#include "Const.h"

class StatusFactory; 

class AroundStrikeAbility : public Ability{
public:
	AroundStrikeAbility(StatusFactory* newStatusFactory);

	AbilityType getType() { return AbilityType::AROUND_STRIKE; }
	int getEnergyCost() { return AROUND_STRIKE_COST; }
	bool needsCell() { return false; }
	bool use(Robot& user, Level* level);
	bool use(Robot& user, Level* level, int cellX, int cellY) { return false; }
	void upgrade();
	int getUpgrades() { return upgrades; }
	std::string getInfo() { return "damage " + std::to_string(damage) + ", radius " + std::to_string(radius) + ", overload"; }

private:
	int radius;
	int damage;
	int upgrades;
	StatusFactory* statusFactory;
};

#endif