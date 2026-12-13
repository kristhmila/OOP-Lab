#ifndef STATUS_H
#define STATUS_H

#include "StatusType.h"

class Robot;

class Status{
public:
	virtual ~Status() = 0;

	virtual StatusType getType() = 0;
	virtual int getValue() = 0;
	virtual void addValue(int num) = 0;
	virtual bool blocksMovement() = 0;
	virtual bool blocksAbilities() = 0;
	virtual void onAbilityBlocked() = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual void onTurnEnd(Robot& owner) = 0;
	virtual bool isExpired() = 0;
};

#endif