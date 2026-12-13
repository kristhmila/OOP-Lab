#include "StatusFactory.h"
#include "SlowStatus.h"
#include "OverloadStatus.h"
#include "BurnStatus.h"
#include "ShieldStatus.h"
#include "Const.h"

Status* StatusFactory::create(StatusType type, int value){
	switch (type){
	case StatusType::SLOW:  
		return new SlowStatus(value); 
	case StatusType::OVERLOAD: 
		return new OverloadStatus();
	case StatusType::BURN: 
		return new BurnStatus(value);
	case StatusType::SHIELD:
		return new ShieldStatus(value);
	}
	return nullptr;
}

Status* StatusFactory::createDefault(StatusType type){
	switch (type){
	case StatusType::SLOW:
		return create(type, SLOW_DEFAULT_TURNS);
	case StatusType::OVERLOAD:
		return create(type, 1);
	case StatusType::BURN:
		return create(type, BURN_DEFAULT_TURNS);
	case StatusType::SHIELD:
		return create(type, SHIELD_DEFAULT_SIZE);
	}
	return nullptr;
}