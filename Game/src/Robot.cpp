#include "Robot.h"
#include "Const.h"
#include "MathUtils.h"

Robot::Robot(int newMaxHealth, int newMaxEnergy, int newExperienceToRankUp, int newAttackPower, RobotType newType){
	maxHealth = newMaxHealth;
	health = maxHealth;

	maxEnergy = newMaxEnergy;
	energy = maxEnergy;

	experienceToRankUp = newExperienceToRankUp;
	experience = START_EXPERIENCE;

	attackPower = newAttackPower;
	rank = START_RANK;

	type = newType;
	speed = START_SPEED;
	abilityCount = 0;
	statusCount = 0;
	rankRewards = 0;
}

Robot::~Robot(){
	int i = 0;
	while (i < abilityCount){
		delete abilities[i];
		i += 1;
	}

	i = 0;
	while (i < statusCount){
		delete statuses[i];
		i += 1;
	}
}

void Robot::takeDamage(int num){
	int rest = num;

	int i = 0;
	while (i < statusCount){ 
		rest = statuses[i]->absorbDamage(rest); 
		i += 1;
	}

	health = MathUtils::limitValue(health - rest, maxHealth);
}

void Robot::healing(int num){
	health = MathUtils::limitValue(health + num, maxHealth);
}

void Robot::spendEnergy(int num){
	energy = MathUtils::limitValue(energy - num, maxEnergy);
}

void Robot::restoreEnergy(int num){
	energy = MathUtils::limitValue(energy + num, maxEnergy);
}

void Robot::updateExperience(int num){
	experience = experience + num;

	while (experience >= experienceToRankUp){
		rankUp();
	}
}

void Robot::dealDamage(Robot& victim, int damage){
	victim.takeDamage(damage); 

	if (victim.isAlive() == false){
		updateExperience(EXP_FOR_KILL);
	}
}

void Robot::rankUp(){
	experience = experience - experienceToRankUp;
	rank = rank + 1;
	maxHealth = maxHealth + RANK_UP_HEALTH;
	maxEnergy = maxEnergy + RANK_UP_ENERGY;
	attackPower = attackPower + RANK_UP_ATTACK;
	experienceToRankUp = experienceToRankUp + RANK_UP_EXP_STEP;
	rankRewards = rankRewards + 1;
}

InteractResult Robot::interact(Robot& otherRobot){
	if (type != otherRobot.type){ 
		if (energy >= ATTACK_ENERGY_COST){
			spendEnergy(ATTACK_ENERGY_COST); 
			dealDamage(otherRobot, attackPower);
			return InteractResult::ATTACKED;
		}
		return InteractResult::NOT_ENOUGH_ENERGY;
	}

	healing(HEAL_ON_INTERACT); 
	return InteractResult::HEALED;
}

bool Robot::hasAbility(AbilityType abilityType){
	int i = 0;
	while (i < abilityCount){
		if (abilities[i]->getType() == abilityType){
			return true;
		}
		i += 1;
	}
	return false;
}

bool Robot::upgradeAbility(AbilityType abilityType){
	int i = 0;
	while (i < abilityCount){
		if (abilities[i]->getType() == abilityType){
			abilities[i]->upgrade();
			return true;
		}
		i += 1;
	}
	return false;
}

bool Robot::addAbility(Ability* ability){
	if (abilityCount >= MAX_ABILITIES || hasAbility(ability->getType())){ 
		delete ability;
		return false;
	}

	abilities[abilityCount] = ability;
	abilityCount += 1;
	return true;
}

bool Robot::abilityNeedsCell(int index){
	if (index < 0 || index >= abilityCount){
		return false;
	}
	return abilities[index]->needsCell();
}

AbilityResult Robot::useAbility(int index, Level* level, int cellX, int cellY){
	if (index < 0 || index >= abilityCount){
		return AbilityResult::NO_SUCH_ABILITY;
	}

	if (tryBlockAbility()){
		return AbilityResult::BLOCKED; 
	}

	Ability* ability = abilities[index];  

	if (energy < ability->getEnergyCost()){ 
		return AbilityResult::NOT_ENOUGH_ENERGY;
	}

	bool ok = false;
	if (ability->needsCell()){
		ok = ability->use(*this, level, cellX, cellY);
	}
	else{
		ok = ability->use(*this, level);
	}

	if (ok == false){ 
		return AbilityResult::INVALID_CELL;
	}

	spendEnergy(ability->getEnergyCost());
	return AbilityResult::USED;
}

int Robot::findStatus(StatusType statusType){
	int i = 0;
	while (i < statusCount){
		if (statuses[i]->getType() == statusType){
			return i; 
		}
		i += 1;
	}
	return NOT_FOUND;
}

void Robot::addStatus(Status* status){
	int index = findStatus(status->getType());

	if (index != NOT_FOUND){
		statuses[index]->addValue(status->getValue());
		delete status;
		return;
	}

	if (statusCount >= MAX_STATUSES){
		delete status;
		return;
	}

	statuses[statusCount] = status;
	statusIsNew[statusCount] = true; 
	statusCount = statusCount + 1;
}

bool Robot::canMove(){
	int i = 0;
	while (i < statusCount){
		if (statuses[i]->blocksMovement()){
			return false;
		}
		i += 1;
	}
	return true;
}

bool Robot::tryBlockAbility(){
	bool blocked = false; 

	int i = 0;
	while (i < statusCount){
		if (statuses[i]->blocksAbilities()){
			statuses[i]->onAbilityBlocked();
			blocked = true; 
		}
		i += 1;
	}

	if (blocked){ 
		removeExpiredStatuses(); 
	}
	return blocked;
}

void Robot::endTurn(){
	int i = 0;
	while (i < statusCount){
		if (statusIsNew[i] == false){ 
			statuses[i]->onTurnEnd(*this);
		}
		i += 1;
	}

	i = 0;
	while (i < statusCount){ 
		statusIsNew[i] = false; 
		i += 1; 
	}

	removeExpiredStatuses();
}

void Robot::removeExpiredStatuses(){
	int i = 0;
	while (i < statusCount){
		if (statuses[i]->isExpired()){
			delete statuses[i];  

			int j = i;
			while (j < statusCount - 1){
				statuses[j] = statuses[j + 1];
				statusIsNew[j] = statusIsNew[j + 1];
				j += 1;
			}
			statusCount -= 1;
		}
		else{
			i += 1;
		}
	}
}
void Robot::raiseRank(int times){
	int i = 0;
	while (i < times){
		experience = experienceToRankUp;
		rankUp();
		i += 1;
	}
	rankRewards = 0;
	health = maxHealth;
	energy = maxEnergy;
}
void Robot::prepareForNextLevel(){
	energy = maxEnergy;

	int i = 0;
	while (i < statusCount){
		delete statuses[i];
		i += 1;
	}
	statusCount = 0;
}
void Robot::restoreStats(int newHealth, int newMaxHealth, int newEnergy, int newMaxEnergy, int newExperience, int newExperienceToRankUp, int newAttackPower, int newRank, int newSpeed, int newRankRewards){
	health = newHealth;
	maxHealth = newMaxHealth;
	energy = newEnergy;
	maxEnergy = newMaxEnergy;
	experience = newExperience;
	experienceToRankUp = newExperienceToRankUp;
	attackPower = newAttackPower;
	rank = newRank;
	speed = newSpeed;
	rankRewards = newRankRewards;
}