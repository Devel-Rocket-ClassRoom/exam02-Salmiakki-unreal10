#pragma once
#include <string>
#include <vector>
#include "Actor.h"
#include "Effect.h"
using namespace std;

//this class shows the properties of a card, which could be a randomly drawn action(Attack/Defense/Skill)/item that the players should used in a combat.

enum class CardType
{
	Attack,
	Defense,
	Buff,
	Consumeable
};



struct Card
{
	string Name;
	CardType Type;
	vector<Effect> Effects;
};

