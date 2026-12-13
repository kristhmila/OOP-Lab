#ifndef ROBOT_H
#define ROBOT_H

#include "Entity.h"
#include "RobotType.h"
#include "InteractResult.h"
#include "Ability.h"
#include "AbilityResult.h"
#include "Status.h"
#include "Const.h"

class Level;

class Robot : public Entity{
public:
	Robot(int newMaxHealth, int newMaxEnergy, int newExperienceToRankUp, int newAttackPower, RobotType newType);
	~Robot();

	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;

	bool isAlive() const { return health > 0; }
	bool isFullHealth() const { return health == maxHealth; }
	int currentHealth() const { return health; }
	int getMaxHealth() const { return maxHealth; }
	int currentEnergy() const { return energy; }
	RobotType getType() const { return type; }
	int getSpeed() const { return speed; }
	void setSpeed(int newSpeed) { speed = newSpeed; }
	int getRank() const { return rank; }
	int getAbilityCount() const { return abilityCount; }
	Ability* getAbility(int index) const { return abilities[index]; }
	int getStatusCount() const { return statusCount; }
	Status* getStatus(int index) const { return statuses[index]; }
	int getRankRewards() const { return rankRewards; }
	void useRankReward() { if (rankRewards > 0) rankRewards = rankRewards - 1; }
	bool upgradeAbility(AbilityType abilityType);

	void takeDamage(int num);
	void healing(int num);
	void spendEnergy(int num);
	void restoreEnergy(int num);
	void updateExperience(int num);
	void dealDamage(Robot& victim, int damage);
	void raiseRank(int times);

	InteractResult interact(Robot& otherRobot);

	bool hasAbility(AbilityType abilityType);
	bool addAbility(Ability* ability);
	bool abilityNeedsCell(int index);
	AbilityResult useAbility(int index, Level* level, int cellX, int cellY);

	void addStatus(Status* status);
	bool canMove();
	void endTurn();
	void prepareForNextLevel();
	int getMaxEnergy() const { return maxEnergy; }
	int getExperience() const { return experience; }
	int getExperienceToRankUp() const { return experienceToRankUp; }
	int getAttackPower() const { return attackPower; }
	bool isStatusNew(int index) const { return statusIsNew[index]; }
	void setStatusNew(int index, bool value) { statusIsNew[index] = value; }
	void restoreStats(int newHealth, int newMaxHealth, int newEnergy, int newMaxEnergy, int newExperience, int newExperienceToRankUp, int newAttackPower, int newRank, int newSpeed, int newRankRewards);

private:
	void rankUp();
	int findStatus(StatusType statusType);
	bool tryBlockAbility();
	void removeExpiredStatuses();

	int health;
	int maxHealth;
	int energy;
	int maxEnergy;
	int experience;
	int experienceToRankUp;
	int attackPower;
	int rank;
	RobotType type;
	int speed;
	Ability* abilities[MAX_ABILITIES];
	int abilityCount;
	Status* statuses[MAX_STATUSES];
	bool statusIsNew[MAX_STATUSES];
	int statusCount;
	int rankRewards;
};

#endif