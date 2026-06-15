#pragma once
#include <memory>
#include <vector>
#include "Weapon.h"
#include "CardPile.h"
#include "Card.h"
using namespace std;

class Moves;

class Actor
{
protected:
	int MaxHealth		= 1;
	int Health			= MaxHealth;
	int DefaultDefense	= 0;
	int DefaultAttack	= 0;
	int Defense			= DefaultDefense;
	int Attack			= DefaultAttack;
	int Mana			= 0;
	int Strength		= 10;
	int Charisma		= 10;
	string Name			= "더미";
	unique_ptr<Weapon>			EquippedWeapon;
	vector <unique_ptr<Moves>>  PossessingMoves;
	vector <ActiveEffect>		ActorActiveEffects;
	EffectConditionType			EffectState = EffectConditionType::None;
	//CardPile Hand;
public:
	Actor()				= default;
	Actor(
		int MaxHealth,
		unsigned int Defense, 
		unsigned int Attack,
		int Charisma	= 10
	)
		: MaxHealth(MaxHealth),
		  Health(MaxHealth),
		  Defense(Defense),
		  Attack(Attack),
		  Charisma(Charisma)
	{}

	vector <string>				GetStatusLines();
	vector <string>				GetMovesLines(int Index = 0);
	vector <unique_ptr<Moves>>& GetPossessingMoves();
	vector<Moves*> GetAttackMoves();
	vector<Moves*> GetDefenseMoves();

	inline void	TakeDamage(int inDamage) 
	{
		Health -= inDamage; 
		if (Health < 0)
		{
			Health = 0;
		}
	}
	inline void	IncreaseDefense(int inDefense) {Defense += inDefense;}
	inline void	IncreaseAttack(int inAttack) {Attack += inAttack;}
	inline unsigned int GetHealth() {return Health;}
	inline unsigned int GetAttack() {return Attack;}
	inline unsigned int GetDefense() {return Defense;}
	inline void ResetAttack() { Attack = DefaultAttack; }
	inline void ResetDefense() { Defense = DefaultDefense; }
	inline string GetName() {return Name;}
	//
	inline EffectConditionType	GetEffectState() { return EffectState; }
	
	inline vector<ActiveEffect> GetActiveEffects() { return ActorActiveEffects; }
	bool HasEffectState(EffectConditionType inState) const;
	void AddEffect(Effect inEffect, EffectConditionType inEffectCondition);
	void UpdateEffects();
	
};

