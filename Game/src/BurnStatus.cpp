#include "BurnStatus.h"
#include "Robot.h"
#include "Const.h" 

BurnStatus::BurnStatus(int newTurns){
	turns = newTurns;
}

void BurnStatus::onTurnEnd(Robot& owner){
	owner.takeDamage(BURN_DAMAGE_PER_TURN);
	turns -= 1; 
}