#ifndef ABILITYFACTORY_H
#define ABILITYFACTORY_H

#include "Ability.h"
#include "RandomGenerator.h"

class StatusFactory;

class AbilityFactory{
public:
	AbilityFactory(RandomGenerator* newRandomGenerator, StatusFactory* newStatusFactory);

	Ability* create(AbilityType type); 
	Ability* createRandomForEnemy();    

private:
	RandomGenerator* randomGenerator;
	StatusFactory* statusFactory;
};

#endif