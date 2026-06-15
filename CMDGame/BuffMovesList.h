#pragma once
#include "Moves.h"
class BuffAttack : public Moves
{
public:
	BuffAttack()
	{
		MoveType = MoveTypes::BUFF;
		Cooldown = 3;
		Speed = 3;
		Effects.push_back({ EffectType::Block, 2, EffectDurationType::ForaGame});
	}
};
