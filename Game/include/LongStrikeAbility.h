#ifndef LONGSTRIKEABILITY_H
#define LONGSTRIKEABILITY_H

#include <string>
#include "Ability.h"
#include "Const.h"

class StatusFactory;

class LongStrikeAbility : public Ability{
public:
	LongStrikeAbility(StatusFactory* newStatusFactory);

	AbilityType getType() { return AbilityType::LONG_STRIKE; }
	int getEnergyCost() { return LONG_STRIKE_COST; }
	bool needsCell() { return true; }
	bool use(Robot& user, Level* level, int cellX, int cellY);
    bool use(Robot& user, Level* level) { return false; }
	void upgrade();
	int getUpgrades() { return upgrades; }
	std::string getInfo() { return "damage " + std::to_string(damage) + ", radius " + std::to_string(radius) + ", burn"; }

private:
	int radius;
	int damage;
	int upgrades;
	StatusFactory* statusFactory;
};

#endif