#include "BattleSystem.h"

void BattleSystem::EnterBattleState()
{
	while (1)
	{
		UI::ShowUI(Battler, EnemyinBattle, MoveIndex, 0);
		UI::ShowEnemyMoveIcons(EnemyinBattle, EnemyMoveOrder);
		switch (CurrentState)
		{
		case BattleState::DETERMINENEMYMOVES:

			DetermineEnemyMoves();
			break;

		case BattleState::CHOOSINGCARD:

			UI::UIElements |= CURSOR;
			_getch();
			ChoosingCard();
			break;

		case BattleState::CHOOSINGMOVE:

			ChoosingMove();
			break;

		case BattleState::HASSELECTEDMOVE:

			HasSelectedMove();
			break;

		case BattleState::RESOLVEMOVES:

			ResolveMoves();
			break;
		case BattleState::ENDBATTLE:
			EndBattle();
			return;

		default:
			return;
		}
	}
}

void BattleSystem::DetermineEnemyMoves()
{
	if (EnemyMoveOrder.size() == 0)
	{
		EnemyMoveOrder.clear();
		for (int i = 0; i < EnemyinBattle.GetAttackMoves().size(); i++)
		{
			EnemyMoveOrder.push_back(i);
		}
		random_shuffle(EnemyMoveOrder.begin(), EnemyMoveOrder.end());
		//reverse(EnemyMoveOrder.begin(), EnemyMoveOrder.end());
	}
	CurrentState = BattleState::CHOOSINGCARD;
}

void BattleSystem::ChoosingCard()
{
	CurrentState = BattleState::CHOOSINGMOVE;
}

void BattleSystem::ChoosingMove()
{
	UI::UIElements |= MOVES | TOOLTIP | MOVEDESCRIPTION;
	UI::SetCursorPos(UI::MovesX - 2, UI::MovesY + 1);
	MoveIndex = 0;
	vector<unique_ptr<Moves>>& PossessingMoves = Battler.GetPossessingMoves();

	while(1)
	{
		UI::ShowUI(Battler, EnemyinBattle, MoveIndex, 0);
		UI::ShowEnemyMoveIcons(EnemyinBattle, EnemyMoveOrder);

		switch (GetInput())
		{
		case('s'):

			if (MoveIndex + 1 < (PossessingMoves).size())
			{
				UI::SetCursorPos(UI::CursorX, UI::CursorY + 2);
				MoveIndex++;
			}
			break;

		case('w'):

			if (MoveIndex > 0)
			{
				UI::SetCursorPos(UI::CursorX, UI::CursorY - 2);
				MoveIndex--;
			}
			break;

		case('z'):

			//SelectedMove = &(*PossessingMoves[MoveIndex]);
			if (!Battler.GetPossessingMoves()[MoveIndex]->IsAvailable())
			{
				UI::ShowToolTipMessage(UI::MoveSelectedX, UI::MoveSelectedY,"아직 사용할 수 없는 기술입니다.");
				_getch();
			}
			else
			{
				UI::UIElements &= ~MOVES;
				CurrentState = BattleState::HASSELECTEDMOVE;
			}
			return;

		case('x'):

			UI::UIElements &= ~(MOVES | TOOLTIP | MOVEDESCRIPTION);
			CurrentState = BattleState::CHOOSINGCARD;
			return;
		}
	}
}

void BattleSystem::HasSelectedMove()
{
	UI::UIElements |= ASKENDTURN | MOVESELECTED;
	UI::ShowUI(Battler, EnemyinBattle, MoveIndex, 0);
	UI::ShowEnemyMoveIcons(EnemyinBattle, EnemyMoveOrder);

	if (YesOrNO(true))
	{
		UI::UIElements &= ~(ASKENDTURN | CURSOR);
		CurrentState = BattleState::RESOLVEMOVES;
	}
	else
	{
		UI::UIElements &= ~(MOVEDESCRIPTION | ASKENDTURN | MOVESELECTED);
		//SelectedMove = nullptr;
		CurrentState = BattleState::CHOOSINGCARD;
	}
	return;
}

void BattleSystem::ResolveMoves()
{
	UI::UIElements &= ~(ASKENDTURN | MOVESELECTED | MOVEDESCRIPTION | CURSOR);
	UI::ShowUI(Battler, EnemyinBattle, MoveIndex);
	UI::ShowEnemyMoveIcons(EnemyinBattle, EnemyMoveOrder);

	Moves* EnemyTempMove	= EnemyinBattle.GetAttackMoves()[EnemyMoveOrder.back()];
	Moves* BattlerTempMove	= Battler.GetPossessingMoves()[MoveIndex].get();

	BattlerTempMove->StartCooldown();

	int EnemyTotalValue		= EnemyTempMove->GetValue();
	int BattlerTotalValue	= BattlerTempMove->GetValue();

	CalculateMoveValue(EnemyinBattle, EnemyTempMove, EnemyTotalValue);
	CalculateMoveValue(Battler, BattlerTempMove, BattlerTotalValue);

	Actor* FirstActor = nullptr;
	Actor* SecondActor = nullptr;

	Moves* FirstMove = nullptr;
	Moves* SecondMove = nullptr;

	EffectConditionType* FirstActorState = nullptr;
	EffectConditionType* SecondActorState = nullptr;

	bool SameSpeed = false;
	if (EnemyTempMove->GetSpeed() > BattlerTempMove->GetSpeed())
	{
		FirstActor = &EnemyinBattle;
		SecondActor = &Battler;

		FirstMove = EnemyTempMove;
		SecondMove = BattlerTempMove;

		FirstActorState = &EnemyTempEffectState;
		SecondActorState = &BattlerTempEffectState;
	}
	else if (EnemyTempMove->GetSpeed() < BattlerTempMove->GetSpeed())
	{
		FirstActor =  &Battler;
		SecondActor = &EnemyinBattle;

		FirstMove = BattlerTempMove;
		SecondMove =  EnemyTempMove;

		FirstActorState = &BattlerTempEffectState;
		SecondActorState = &EnemyTempEffectState;
	}
	else
	{
		SameSpeed = true;
		BattlerTempEffectState |= EffectConditionType::TargetSameSpeed;
		EnemyTempEffectState |= EffectConditionType::TargetSameSpeed;
		if (!Battler.HasEffectState(EffectConditionType::Staggered | EffectConditionType::IsStunned))
		{
			EnemyTempMove->ApplyMove(Battler, EnemyinBattle, EnemyTempEffectState, false);
			UI::ShowToolTipMessage(2, 2, EnemyinBattle.GetName() + " " + EnemyTempMove->GetName() + " 사용");
		}
		else
		{
			UI::ShowToolTipMessage(2, 2, Battler.GetName() + "는(은) 움직일 수 없다.");
			Sleep(800);
		}

		if (!EnemyinBattle.HasEffectState(EffectConditionType::Staggered | EffectConditionType::IsStunned))
		{
			BattlerTempMove->ApplyMove(EnemyinBattle, Battler, BattlerTempEffectState, false);
			UI::ShowToolTipMessage(2, 3, Battler.GetName() + " " + BattlerTempMove->GetName() + " 사용");
		}
		else
		{
			UI::ShowToolTipMessage(2, 2, EnemyinBattle.GetName() + "는(은) 움직일 수 없다.");
		}
		Sleep(800);
		int TotalDamagetoEnemy = Battler.GetAttack() - EnemyinBattle.GetDefense();
		int TotalDamagetoBattler = EnemyinBattle.GetAttack() - Battler.GetDefense();
		if (TotalDamagetoEnemy < 0) TotalDamagetoEnemy = 0;
		if (TotalDamagetoBattler < 0) TotalDamagetoBattler = 0;
		EnemyinBattle.TakeDamage(TotalDamagetoEnemy);
		Battler.TakeDamage(TotalDamagetoBattler);
		UI::ShowUI(Battler, EnemyinBattle, MoveIndex);

		if (Battler.GetHealth() <= 0 || EnemyinBattle.GetHealth() <= 0)
		{
			CurrentState = BattleState::ENDBATTLE;
			return;
		}
	}

	if (!SameSpeed)
	{
		*FirstActorState  |= EffectConditionType::TargetFaster;
		*SecondActorState |= EffectConditionType::TargetSlower;

		if (FirstMove->GetMoveType() == MoveTypes::ATTACK)
		{
			*FirstActorState |= EffectConditionType::OnHit;
		}
		else if ((FirstMove->GetMoveType() == MoveTypes::DEFENSE) &&
			(SecondMove->GetMoveType() == MoveTypes::ATTACK))
		{
			*FirstActorState |= EffectConditionType::OnBlock;
		}

		if (!FirstActor->HasEffectState(EffectConditionType::Staggered | EffectConditionType::IsStunned))
		{
			FirstMove->ApplyMove(*SecondActor, *FirstActor, *FirstActorState);
			UI::ShowToolTipMessage(2, 2, FirstActor->GetName() + " " + FirstMove->GetName() + " 사용");
			if (SecondActor->GetHealth() <= 0 )
			{
				CurrentState = BattleState::ENDBATTLE;
				return;
			}
		}
		else
		{
			UI::ShowToolTipMessage(2, 2, FirstActor->GetName() + "는(은) 움직일 수 없다.");
		}
		Sleep(800);
		UI::ShowUI(Battler, EnemyinBattle, MoveIndex);
		if (!SecondActor->HasEffectState(EffectConditionType::Staggered | EffectConditionType::IsStunned))
		{
			SecondMove->ApplyMove(*FirstActor, *SecondActor, *SecondActorState);
			UI::ShowToolTipMessage(2, 2, SecondActor->GetName() + " " + SecondMove->GetName() + " 사용");
			if (FirstActor->GetHealth() <= 0)
			{
				CurrentState = BattleState::ENDBATTLE;
				return;
			}
		}
		else
		{
			UI::ShowToolTipMessage(2, 2, SecondActor->GetName() + "는(은) 움직일 수 없다.");
		}
		Sleep(800);
		//*FirstActorState = EffectConditionType::None;
		//*SecondActorState = EffectConditionType::None;
	}

	for (unique_ptr<Moves>& eachMove : Battler.GetPossessingMoves())
    {
        eachMove->ReduceCooldown();
    }

	Battler.ResetAttack();
	EnemyinBattle.ResetAttack();
	Battler.ResetDefense();
	EnemyinBattle.ResetDefense();
	Battler.UpdateEffects();
	EnemyinBattle.UpdateEffects();
	EnemyMoveOrder.pop_back();
	CurrentState = BattleState::DETERMINENEMYMOVES;
	return;
}

void BattleSystem::CalculateMoveValue(Actor& inActor, Moves* inMove, int inValue)
{
	for (ActiveEffect& eachEffect : inActor.GetActiveEffects())
	{
		if (eachEffect.EffectState == (EffectConditionType::HasBuffedAttack | EffectConditionType::HasBuffedDefense | EffectConditionType::HasBuffedSpeed))
		{
			inValue += eachEffect.Value;
		}
		else if (eachEffect.EffectState == (EffectConditionType::HasNerfedAttack | EffectConditionType::HasNerfedDefense | EffectConditionType::HasNerfedSpeed))
		{
			inValue -= eachEffect.Value;
		}
	}

	if (inMove->GetMoveType() == MoveTypes::ATTACK)
	{
		inActor.IncreaseAttack(inValue);
	}
	else if (inMove->GetMoveType() == MoveTypes::DEFENSE)
	{
		inActor.IncreaseDefense(inValue);
	}

}

//void BattleSystem::RefreshEffects()
//{
//	for (ActorActiveEffects eachEffect : BattlerActiveEffects)
//	{
//		if (static_cast<int>(eachEffect.GetEffectCondition()) & static_cast<int>(Battler.GetEffectState())
//			&& eachEffect.GetRemainingTurns() == 0)
//		{
//			Battler.SubEffectState(eachEffect.GetEffectCondition());
//		}
//		eachEffect.ReduceRemainingTurns();
//	}
//	for (ActorActiveEffects eachEffect : EnemyActiveEffects)
//	{
//		if (static_cast<int>(eachEffect.GetEffectCondition()) & static_cast<int>(EnemyinBattle.GetEffectState())
//			&& eachEffect.GetRemainingTurns() == 0)
//		{
//			EnemyinBattle.SubEffectState(eachEffect.GetEffectCondition());
//		}
//		eachEffect.ReduceRemainingTurns();
//	}
//}

char BattleSystem::GetInput()
{
	char YourInput = _getch();
	return YourInput;
}

void BattleSystem::EndBattle()
{
	for (unique_ptr<Moves>& eachMove : Battler.GetPossessingMoves())
	{
		eachMove->ResetCooldown();
	}
	return;
}

bool BattleSystem::YesOrNO(bool popMessage)
{
	
	int Index = 0;
	UI::SetCursorPos(UI::YesOrNoX - 3, UI::YesOrNoY);
	if (popMessage) {
		UI::UIElements |= YESORNO;
	}
	while(1)
	{
		UI::ShowUI(Battler, EnemyinBattle, MoveIndex, Index);
		UI::ShowEnemyMoveIcons(EnemyinBattle, EnemyMoveOrder);
		switch (GetInput())
		{

		case('a'):
			Index = 0;
			UI::SetCursorPos(UI::YesOrNoX - 3, UI::YesOrNoY);
			break;

		case('d'):

			Index = 1;
			UI::SetCursorPos(UI::YesOrNoX + 9 , UI::YesOrNoY);
			break;

		case('z'):

			UI::UIElements &= ~YESORNO;
			return (Index) ? false : true;

		case('x'):

			UI::UIElements &= ~YESORNO;
			return false;
		}
	}
	
}