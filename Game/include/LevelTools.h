#ifndef LEVELTOOLS_H
#define LEVELTOOLS_H

class RandomGenerator;
class AbilityFactory;
class StatusFactory;

struct LevelTools{
	RandomGenerator* randomGenerator;
	AbilityFactory* abilityFactory;
	StatusFactory* statusFactory;
};

#endif