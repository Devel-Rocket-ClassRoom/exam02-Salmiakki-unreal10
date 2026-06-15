#pragma once
#include "Moves.h"
class DefenseMoves : public Moves
{
public:
	DefenseMoves()
	{ 
		MoveType = MoveTypes::DEFENSE;
		Description			= " 피해를 ({}) 방어합니다.";
	}
};


class Block : public DefenseMoves
{
public:
	Block()
	{
		Name				= "【가드 】";
		Value			   += 20;
		Cooldown			= 0;
		Speed				= 5;
		Effects.push_back({ EffectType::Block, 20 });
	}
};

class Dodge : public DefenseMoves
{
public:
	Dodge()
	{
		Name				= "【회피 】";
		Description			= " 공격을 {keyword} 합니다. ";
		Cooldown			= 0;
		Speed				= 3;
		Effects.push_back({ EffectType::Dodge});
	}
};

class Parry : public DefenseMoves
{
public:
	Parry()
	{
		// Stun on Block AND if Target is Slower or Same Speed as the user.
		Effects.push_back({ EffectType::Stun, 0, EffectDurationType::NextTurn, EffectConditionType::OnBlock | EffectConditionType::TargetSameSpeed | EffectConditionType::TargetSameSpeed });

		Name = "【패리 】";
		Description += " 방어 시 적을 {keyword} 시킵니다. ";
		Value += 15;
		Cooldown = 2;
		Speed = 3;

		Effects.push_back({ EffectType::Block, 6 });
	}
};