#ifndef TELEPORTABILITY_H
#define TELEPORTABILITY_H

#include "Ability.h"
#include "Const.h"
#include <string>

class TeleportAbility : public Ability{
public:
	TeleportAbility();

	AbilityType getType() { return AbilityType::TELEPORT; }
	int getEnergyCost() { return energyCost; }
	bool needsCell() { return true; }
	bool use(Robot& user, Level* level, int cellX, int cellY);
    bool use(Robot& user, Level* level) { return false; }
	void upgrade();
	int getUpgrades() { return upgrades; }
    std::string getInfo() { return "radius " + std::to_string(radius); }

private:
	int radius;
	int upgrades;
	int energyCost;
};

#endif