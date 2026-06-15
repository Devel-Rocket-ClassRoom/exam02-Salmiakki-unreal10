#pragma once
#include <memory>
#include <vector>
#include "Weapon.h"
#include "AttackMovesList.h"
#include "DefenseMovesList.h"
using namespace std;

class CursedSword :public Weapon
{

public:
	CursedSword()
		: Weapon("저주받은 검")
	{
	}
	vector<unique_ptr<Moves>>
		CreateMoveSet() const override
	{
		vector<unique_ptr<Moves>> MoveSet;
		MoveSet.push_back(make_unique<Slash3>());
		MoveSet.push_back(make_unique<Slash3>());
		MoveSet.push_back(make_unique<QuickAttack>());
		MoveSet.push_back(make_unique<FierceAttack3>());
		MoveSet.push_back(make_unique<FierceAttack3>());

		return MoveSet;
	}
};

