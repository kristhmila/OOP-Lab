#include "HealAbility.h"
#include "Robot.h"
#include "StatusFactory.h"

HealAbility::HealAbility(StatusFactory* newStatusFactory){ 
	num = HEAL_ABILITY_POWER;
	statusFactory = newStatusFactory; 
	upgrades = 0;
}

bool HealAbility::use(Robot& user, Level* level){
	(void)level;
	int missing = user.getMaxHealth() - user.currentHealth();

	user.healing(num);   

	if (num > missing){ 
		user.addStatus(statusFactory->create(StatusType::SHIELD, num - missing));
	}
	return true;
}

void HealAbility::upgrade(){
	upgrades += 1;
	num += HEAL_ABILITY_UPGRADE;
}