#pragma once
#include "Sprites.h"
#include "Weapon.h"

struct EnemyData
{
	string EnemyName;
	int EnemyHP;
	const vector<string>* EnemySprite;
	WeaponType Weapon;
};

const EnemyData EnemyTable[]
{
	{"스켈레톤 검사", 20, &s_SkeletonSwordman, WeaponType::CursedSword},
	{"스켈레톤 궁수", 40, &s_SkeletonArcher,WeaponType::CursedSword},
	{"켄타로우스", 120, &s_Umamusume, WeaponType::CursedLance},
	{"기사", 80, &s_Knight, WeaponType::CursedLance},
};



