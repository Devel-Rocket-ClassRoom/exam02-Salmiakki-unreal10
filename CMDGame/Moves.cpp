#include <iostream>
#include "Moves.h"
#include "Actor.h"
#include "Screen.h"

void Moves::ApplyMove(Actor& Target, Actor& Self, EffectConditionType& SelfState, bool applyDamage)
{

	if (Effects.size())
	{
		for (Effect& eachEffect : Effects)
		{
			//
			if (static_cast<int>(SelfState & eachEffect.ConditionType))
			{
				if ((eachEffect.GetEffectType() == EffectType::Stagger) &&
					!Target.HasEffectState(EffectConditionType::Staggered))
				{
					Target.AddEffect(eachEffect, EffectConditionType::Staggered);
				}
				if ((eachEffect.GetEffectType() == EffectType::Stun) &&
					!Target.HasEffectState(EffectConditionType::IsStunned))
				{
					Target.AddEffect(eachEffect, EffectConditionType::IsStunned);
				}
			}
			else
			{
				if (eachEffect.GetEffectType() == EffectType::BonusDamage)
				{
					Self.AddEffect(eachEffect, EffectConditionType::HasBuffedAttack);
				}
				if (eachEffect.GetEffectType() == EffectType::BonusDefense)
				{
					Self.AddEffect(eachEffect, EffectConditionType::HasBuffedDefense);
				}
			}
		}
	}
	int TotalDamage = Self.GetAttack() - Target.GetDefense();
	if (TotalDamage < 0) TotalDamage = 0;
	//if (TotalDamage > 0) SelfState |= EffectConditionType::IsHurt;
	if (applyDamage) Target.TakeDamage(TotalDamage);
}


//returns its description
string	Moves::GetDescription(const int inValue, EffectConditionType inConditions)
{
	string TextColor = "\033[0m";
	if ((inConditions & EffectConditionType::HasBuffedAttack)  == EffectConditionType::HasBuffedAttack ||
		(inConditions & EffectConditionType::HasBuffedDefense) == EffectConditionType::HasBuffedDefense)
	{
		//Green means enhanced
		TextColor = Screen::Text2Green();
	}
	else if ((inConditions & EffectConditionType::HasNerfedAttack)	== EffectConditionType::HasNerfedAttack ||
			 (inConditions & EffectConditionType::HasNerfedDefense) == EffectConditionType::HasNerfedDefense)
	{
		//Red means nerfed
		TextColor = Screen::Text2Red();
	}
	else
	{	//Default color
		TextColor = Screen::Text2Default() + " ";
	}

	string MovesDescription	= Description;
	size_t ValuePos			= MovesDescription.find("{}");
	size_t KeywordPos		= MovesDescription.find("{keyword}");

	int offset = this->GetValue() != 0 ? 12 : 0;
	if (ValuePos != string::npos)
	{
		MovesDescription.replace(ValuePos, 2, (MoveType == MoveTypes::ATTACK ? "✶ ": "❖ ") + TextColor + to_string(this->GetValue()) + "\033[0m");
	}
	if (KeywordPos != string::npos)
	{
		MovesDescription.replace(KeywordPos + offset, 10, Screen::Text2Yellow() + EffectTypeToString(Effects[0].Type) + "\033[0m");
	}

	return MovesDescription;
}

//checks its effect type
bool	Moves::HasEffect(const EffectType inEffect) const
{
	for (const Effect& eachEffect : Effects)
	{
		if (eachEffect.Type == inEffect)
			return true;
	}
	return false;
}

//self-explanatory
string Moves::EffectTypeToString(EffectType inEffect)
{
	switch (inEffect)
	{
	case EffectType::Stun:
		return "기절";
	case EffectType::Stagger:
		return "경직";
	case EffectType::Dodge:
		return "회피";
	default:
		return "";
	}

}

string Moves::MoveTypeToString(MoveTypes inMoveType)
{
	switch (inMoveType)
	{
	case MoveTypes::ATTACK:
		return "[ATTACK]";

	case MoveTypes::DEFENSE:
		return "[DEFENSE]";

	case MoveTypes::BUFF:
		return "[BUFF]";
	}
	return "";
}
