#pragma once
#include <memory>
#include <vector>
#include "Weapon.h"
#include "AttackMovesList.h"
#include "DefenseMovesList.h"
using namespace std;

class OneHandedSword :public Weapon
{
	
public:
	OneHandedSword()
		: Weapon("한손검")
	{
	}
	vector<unique_ptr<Moves>>
		CreateMoveSet() const override
	{
		vector<unique_ptr<Moves>> MoveSet;
		MoveSet.push_back(make_unique<Slash>());
		MoveSet.push_back(make_unique<Smite>());
		MoveSet.push_back(make_unique<FierceAttack>());
		MoveSet.push_back(make_unique<Block>());
		MoveSet.push_back(make_unique<Parry>());
		MoveSet.push_back(make_unique<Dodge>());
		return MoveSet;
	}
};

