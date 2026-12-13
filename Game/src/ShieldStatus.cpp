#include "ShieldStatus.h"

ShieldStatus::ShieldStatus(int newNum){
	num = newNum;
}

int ShieldStatus::absorbDamage(int damage){
	if (damage >= num){ 
		int rest = damage - num;
		num = 0;
		return rest;
	}

	num -= damage;
	return 0;
}