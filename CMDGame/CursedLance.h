#pragma once
#pragma once
#include <memory>
#include <vector>
#include "Weapon.h"
#include "AttackMovesList.h"
#include "DefenseMovesList.h"
using namespace std;

class CursedLance :public Weapon
{

public:
	CursedLance()
		: Weapon("저주받은 창")
	{
	}
	vector<unique_ptr<Moves>>
		CreateMoveSet() const override
	{
		vector<unique_ptr<Moves>> MoveSet;
		MoveSet.push_back(make_unique<Slash2>());
		MoveSet.push_back(make_unique<Slash2>());
		MoveSet.push_back(make_unique<Slash2>());
		MoveSet.push_back(make_unique<FierceAttack2>());
		MoveSet.push_back(make_unique<QuickAttack>());
		MoveSet.push_back(make_unique<Smite2>());

		return MoveSet;
	}
};
