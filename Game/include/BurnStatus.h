#ifndef BURNSTATUS_H
#define BURNSTATUS_H

#include "Status.h"

class BurnStatus : public Status{
public:
	BurnStatus(int newTurns);

	StatusType getType() { return StatusType::BURN; }
	int getValue() { return turns; }
	void addValue(int num) { turns = turns + num; }
	bool blocksMovement() { return false; }
	bool blocksAbilities() { return false; }
	void onAbilityBlocked() { }
	int absorbDamage(int damage) { return damage; } 
	void onTurnEnd(Robot& owner);   
	bool isExpired() { return turns <= 0; }

private:
	int turns; 
};

#endif