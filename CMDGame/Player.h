#pragma once
#include "Actor.h"
#include "OneHandedSword.h"

class Player :public Actor
{
public:
	Player()  //HP, Str, Dex, Cha
		: Actor(100, 0, 0, 10)
	{
		EquippedWeapon= make_unique<OneHandedSword>();
		PossessingMoves = EquippedWeapon->CreateMoveSet();
	}
};

