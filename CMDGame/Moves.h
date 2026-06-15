#pragma once
#include "Effect.h"
#include <vector>
#include <string>
using namespace std;
class Actor;

// This class represents the type of moves that an actor can perform in a combat.
// It contains properties of a move like Name, Cooldown, Speed, and a list of Effects that the move applies when used.
// A vector or array of Moves serves as the moveset of an actor, as well as the moveset of a weapon, which is assigned to the actor when they equip that weapon.
// Player will be allowed to upgrade their moveset by acquiring new weapons or by other means like forging or leveling up.

enum class MoveTypes
{
	ATTACK,
	DEFENSE,
	BUFF
};

class Moves
{
protected:
	string				Name = " ";
	unsigned int		Cooldown = 0;
	unsigned int		CurrentCooldown = 0;
	int					Speed = 0;
	unsigned int		Value = 0;
	vector <Effect>		Effects;
	string				Description = " ";
	MoveTypes			MoveType = MoveTypes::ATTACK;

public :
	Moves()
	{}
	void				ApplyMove(Actor& Target, Actor& Self, EffectConditionType& ActorState, bool applyDamage = true);
	string				GetDescription(const int inValue = 0, EffectConditionType inConditions = EffectConditionType::None);

	bool				HasEffect(const EffectType inEffect) const;
	string				EffectTypeToString(EffectType inEffect);
	string				MoveTypeToString(MoveTypes inMoveType);
	inline string		GetName() const {return Name;}
	inline int			GetValue() const {return Value;}
	inline int			GetSpeed() const {return Speed;}
	inline MoveTypes	GetMoveType() const {return MoveType;}
	inline 
	vector <Effect>	    GetEffects() {return Effects;}

	inline int GetCooldown() const { return CurrentCooldown; }
	inline bool IsAvailable() const { return CurrentCooldown <= 0; }
	inline void StartCooldown()
	{
		CurrentCooldown = Cooldown;
	}
	inline void ReduceCooldown()
	{
		if (CurrentCooldown > 0)
			--CurrentCooldown;
	}
	inline void ResetCooldown()
	{
		CurrentCooldown = 0;
	}
};

