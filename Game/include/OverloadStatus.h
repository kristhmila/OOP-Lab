#ifndef OVERLOADSTATUS_H
#define OVERLOADSTATUS_H

#include "Status.h"

class OverloadStatus : public Status{
public:
	OverloadStatus();

	StatusType getType() { return StatusType::OVERLOAD; }
	int getValue() { return 1; }
	void addValue(int num) { }
	bool blocksMovement() { return false; }
	bool blocksAbilities() { return used == false; }
	void onAbilityBlocked() { used = true; }
	int absorbDamage(int damage) { return damage; }
	void onTurnEnd(Robot& owner) { }
	bool isExpired() { return used; }

private:
	bool used;
};

#endif