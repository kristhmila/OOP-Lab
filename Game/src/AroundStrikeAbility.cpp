#include "AroundStrikeAbility.h"
#include "Robot.h"
#include "Level.h"
#include "MathUtils.h"
#include "StatusFactory.h"

AroundStrikeAbility::AroundStrikeAbility(StatusFactory* newStatusFactory){
	radius = AROUND_STRIKE_RADIUS;
	damage = AROUND_STRIKE_DAMAGE;
	statusFactory = newStatusFactory;
	upgrades = 0;
}

bool AroundStrikeAbility::use(Robot& user, Level* level){
	int i = 0;
	while (i < level->countRobot()){
		Robot* robot = level->getRobot(i);

		if (robot != &user && robot->isAlive()){
			int distance = MathUtils::cellDistance(user.getX(), user.getY(), robot->getX(), robot->getY());
			if (distance <= radius){
				user.dealDamage(*robot, damage);

				if (robot->isAlive()){
					robot->addStatus(statusFactory->createDefault(StatusType::OVERLOAD));
				}
			}
		}

		i += 1;
	}
	return true;
}

void AroundStrikeAbility::upgrade(){
	upgrades += 1;
	radius += AROUND_STRIKE_RADIUS_UPGRADE;
}