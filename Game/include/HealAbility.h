#ifndef HEALABILITY_H
#define HEALABILITY_H

#include <string>
#include "Ability.h"
#include "Const.h"

class StatusFactory;

class HealAbility : public Ability{
public:
	HealAbility(StatusFactory* newStatusFactory);

	AbilityType getType() { return AbilityType::HEAL; }
	int getEnergyCost() { return HEAL_ABILITY_COST; }
	bool needsCell() { return false; }
	bool use(Robot& user, Level* level);
    bool use(Robot& user, Level* level, int cellX, int cellY) { return false; }
	void upgrade();
	int getUpgrades() { return upgrades; }
	std::string getInfo() { return "heal " + std::to_string(num) + ", shield from overheal"; }

private:
	int num;
	int upgrades;
	StatusFactory* statusFactory;
};

#endif