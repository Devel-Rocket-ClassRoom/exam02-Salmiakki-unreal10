#pragma once

//this header file defines the Effect struct and its enums which are used to show what types of effects a move can have, 
// and at what conditions or, for what durations those effects are meant to behave.

enum class EffectType
{
	NoEffect,

	// Effects with Values

	CooldownReduction,
	Block,
	Heal,

	BonusDamage,
	BonusDefense,
	BonusSpeed,
	BonusValue,

	ReduceDamage,
	ReduceDefense,
	ReduceSpeed,

	// Effects w/o Values
	Stagger,				// ??�A?? ???? ?? ??? ?????
	Stun,					// ???? ?? ??? ?????
	Unblockable,			// ??? ???? 50%
	Invincible,				
	Dodge					//??�A?? ???? ?? ??? ???? ???
};

enum class EffectDurationType : int
{
	Instant = 0,
	NextHit = 1,
	NextTurn = 1,
	ForaGame =-1
};

enum class EffectConditionType : int
{
	None			= 0,

	// instantaneous states
	OnHit			= 1 << 0,
	OnBlock			= 1 << 1,
	TargetFaster	= 1 << 2,
	TargetSlower	= 1 << 3,
	TargetSameSpeed = 1 << 4,
	Staggered		= 1 << 5,

	// continuous states
	IsStunned		= 1 << 6,
	IsBleeding		= 1 << 7,
	HasNerfedAttack = 1 << 8,
	HasNerfedDefense= 1 << 9,
	HasBuffedAttack = 1 << 10,
	HasBuffedDefense= 1 << 11,
	HasBuffedSpeed	= 1 << 12,
	HasNerfedSpeed	= 1 << 13,
	IsHurt			= 1 << 14,
};


inline EffectConditionType operator|(EffectConditionType lhs, EffectConditionType rhs)
{
	return static_cast<EffectConditionType>(static_cast<int>(lhs) | static_cast<int>(rhs));
}
inline EffectConditionType operator|=(EffectConditionType& lhs, EffectConditionType rhs)
{
	return (lhs = lhs | rhs);
}
inline EffectConditionType operator&(EffectConditionType lhs, EffectConditionType rhs)
{
	return static_cast<EffectConditionType>(static_cast<int>(lhs) & static_cast<int>(rhs));
}
inline EffectConditionType operator~(EffectConditionType lhs)
{
	return static_cast<EffectConditionType>(~static_cast<int>(lhs));
}

struct Effect
{
	EffectType			Type = EffectType::NoEffect;
	int					Value = 0;
	EffectDurationType	DurationType = EffectDurationType::Instant;
	EffectConditionType	ConditionType = EffectConditionType::None;
	
	inline EffectType GetEffectType() {return Type;}
	inline int GetEffectValue() {return Value;}
	inline EffectDurationType GetEffectDuration() {return DurationType;}
	inline EffectConditionType GetEffectCondition() {return ConditionType;}
};

struct ActiveEffect
{
	int RemainingTurns = 0;
	int Value = 0;
	EffectConditionType EffectState;
	inline EffectConditionType GetEffectCondition() {return EffectState;}
	
};

const Effect DefaultEffects
{

};
const ActiveEffect DefaultActiveEffects
{

};
//EffectConditionType operator&(EffectConditionType lhs, EffectConditionType rhs)
//{
//	return (EffectConditionType)((int)(lhs) & (int)(rhs));
//}
