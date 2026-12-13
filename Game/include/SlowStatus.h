#ifndef SLOWSTATUS_H
#define SLOWSTATUS_H

#include "Status.h"

class SlowStatus : public Status{
public:
	SlowStatus(int newTurns);

	StatusType getType() { return StatusType::SLOW; }
	int getValue() { return turns; }
	void addValue(int num) { turns = turns + num; }
	bool blocksMovement() { return turns > 0; }
	bool blocksAbilities() { return false; }
	void onAbilityBlocked() { }
	int absorbDamage(int damage) { return damage; }
	void onTurnEnd(Robot& owner) { turns = turns - 1; }
	bool isExpired() { return turns <= 0; }

private:
	int turns;
};

#endif