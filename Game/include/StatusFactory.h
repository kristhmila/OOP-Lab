#ifndef STATUSFACTORY_H
#define STATUSFACTORY_H

#include "Status.h"

class StatusFactory{
public:
	Status* create(StatusType type, int value);
	Status* createDefault(StatusType type);
};

#endif