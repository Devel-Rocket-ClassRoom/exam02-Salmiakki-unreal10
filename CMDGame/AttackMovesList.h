#pragma once
#include "Moves.h"
class AttackMoves: public Moves
{
protected:
	unsigned int Atk = 0;
	
public:
	AttackMoves()
	{
		Description = " 피해를 ({}) 줍니다.";
	}
	//virtual void ApplyMove(Actor& Target) override
	//{
	//	// Implement the logic to apply the attack move to the target actor.
	//	// This may involve reducing the target's health based on the Atk value,
	//	// applying any effects, and handling cooldowns and speed.
	//}


	// aborted the implementation of ApplyMove for now, as making another class for managing the combat logic seems more appropriate.

};

class Slash: public AttackMoves
{
public:
Slash()
{
	Name		= "【참격 】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 10;
	Cooldown	= 0;
	Speed		= 2;
}
};
class FierceAttack: public AttackMoves
{
public:
	FierceAttack()
{
	Name		= "【강력한 일격 】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 17;
	Cooldown	= 0;
	Speed		= 1;
}
};

class Smite: public AttackMoves
{
public:
Smite()
{
	Name = "【약점 공격 】";
	Description += " 선제공격 한다면 적을  {keyword}시킵니다.";
	Value = 14;
	Cooldown = 2;
	Speed = 5;
	Effects.push_back({ EffectType::Stagger, 0, EffectDurationType::Instant,
			EffectConditionType::OnHit | EffectConditionType::TargetSlower });
}
};


class Slash2: public AttackMoves
{
public:
Slash2()
{
	Name		= "【몸통박치기 】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 8;
	Cooldown	= 0;
	Speed		= 5;
}
};
class QuickAttack: public AttackMoves
{
public:
QuickAttack()
{
	Name		= "【전광석화 】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 7;
	Cooldown	= 0;
	Speed		= 7;
}
};
class FierceAttack2: public AttackMoves
{
public:
	FierceAttack2()
{
	Name		= "【강력한 일격 】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 17;
	Cooldown	= 0;
	Speed		= 1;
}
};

class Smite2: public AttackMoves
{
public:
Smite2()
{
	Name = "【돌진 】";
	Description += " 선제공격 한다면 적을  {keyword}시킵니다.";
	Value = 30;
	Cooldown = 2;
	Speed = 2;
	Effects.push_back({ EffectType::Stagger, 0, EffectDurationType::Instant,
			EffectConditionType::OnHit | EffectConditionType::TargetSlower });
}
};

class Slash3: public AttackMoves
{
public:
	Slash3()
{
	Name		= "【때리기】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 4;
	Cooldown	= 0;
	Speed		= 3;
}
};
class FierceAttack3: public AttackMoves
{
public:
	FierceAttack3()
{
	Name		= "【쎄게 때리기 】";
	//Description = " 피해를 {} 줍니다.";
	Value		= 20;
	Cooldown	= 0;
	Speed		= 1;
}
};



