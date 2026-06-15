#include "Actor.h"
#include "Moves.h"
#include "Screen.h"
#include <memory>
using namespace std;


vector <string> Actor::GetStatusLines()
{
	string HPbar = "";
	for (int i = 0; i < 20; i++)
	{
		HPbar += ((Health / (float)MaxHealth) * 10 > (i / 2.0f)) ? "◆︎" : "-";
	}
	vector <string> StatusLines;
	StatusLines.push_back("「"+Name+" 」");
	//"     무기: " + (EquippedWeapon ? EquippedWeapon->GetName() : "")
	StatusLines.push_back(" HP: [" + to_string(Health) +"] 【" + HPbar + " 】" );
	string EffectStatus = "";
	for (ActiveEffect& eachEffect : ActorActiveEffects)
	{
		if (static_cast<int>(eachEffect.EffectState & EffectConditionType::Staggered))
		{
			EffectStatus += Screen::Text2Yellow() + "! 경 직 !" + Screen::Text2Default();
		}
		if (static_cast<int>(eachEffect.EffectState & EffectConditionType::IsStunned))
		{
			EffectStatus += Screen::Text2Yellow() + "! 기 절 !" + Screen::Text2Default();
		}
	}
	StatusLines.push_back(EffectStatus);
	return StatusLines;
}

vector <string> Actor::GetMovesLines(int j)
{
	vector <string> MovesLines;
	if (PossessingMoves.size() > 0)
	{
		string TextColor = Screen::Text2Default(); 
		MovesLines.push_back("====[MOVES]====");
		for (size_t i = 0; i < PossessingMoves.size(); ++i)
		{
			if (i == j) 
				TextColor = Screen::MakeTextBold() + " ";
			else
			{
				TextColor = Screen::Text2Default();
			}
			MovesLines.push_back(TextColor+PossessingMoves[i]->GetName());
			MovesLines.push_back(" ");
		}
	}
	MovesLines.push_back(Screen::Text2Default());
	return MovesLines;
}

vector<unique_ptr<Moves>>& Actor::GetPossessingMoves()
{
	return PossessingMoves;
}

vector<Moves*> Actor::GetAttackMoves()
{
	vector<Moves*> Array;
	for (const unique_ptr<Moves>& eachMove : PossessingMoves)
	{
		if (eachMove->GetMoveType() == MoveTypes::ATTACK)
		{
			Array.push_back(eachMove.get());
		}
	}
	return Array;
}
vector<Moves*> Actor::GetDefenseMoves()
{
	vector<Moves*> Array;
	for (const unique_ptr<Moves>& eachMove : PossessingMoves)
	{
		if (eachMove->GetMoveType() == MoveTypes::DEFENSE)
		{
			Array.push_back(eachMove.get());
		}
	}
	return Array;
}

bool Actor::HasEffectState(EffectConditionType inState) const
{
	for (const ActiveEffect& eachEffect : ActorActiveEffects)
	{
		if ((eachEffect.EffectState & inState) != EffectConditionType::None)
		{
			return true;
		}
	}
	return false;
}

void Actor::AddEffect(Effect inEffect, EffectConditionType inEffectCondition)
{
	ActiveEffect TempActiveEffect{
		static_cast<int>(inEffect.DurationType)+1,
		inEffect.Value,
		inEffectCondition
	};
	ActorActiveEffects.push_back(TempActiveEffect);
}

void Actor::UpdateEffects()
{
	for (int i = static_cast<int>(ActorActiveEffects.size()) - 1; i >= 0; i--)
	{
		ActiveEffect& eachActiveEffect = ActorActiveEffects[i];

		
		if (eachActiveEffect.RemainingTurns > 0)
		{
			eachActiveEffect.RemainingTurns--;
		}

		if (eachActiveEffect.RemainingTurns == 0)
		{
			ActorActiveEffects.erase(ActorActiveEffects.begin() + i);
		}
	}
}




