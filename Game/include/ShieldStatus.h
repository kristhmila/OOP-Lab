#ifndef SHIELDSTATUS_H
#define SHIELDSTATUS_H

#include "Status.h"

class ShieldStatus : public Status{
public:
	ShieldStatus(int newNum);

	StatusType getType() { return StatusType::SHIELD; }
	int getValue() { return num; }
	void addValue(int num) { this->num = this->num + num; }
	bool blocksMovement() { return false; }
	bool blocksAbilities() { return false; }
	void onAbilityBlocked() { }
	int absorbDamage(int damage);
	void onTurnEnd(Robot& owner) { }
	bool isExpired() { return num <= 0; }

private:
	int num;
};

#endif