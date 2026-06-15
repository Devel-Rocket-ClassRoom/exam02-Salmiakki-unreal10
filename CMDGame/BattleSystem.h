#pragma once
#include <iostream>
#include < algorithm >
#include <conio.h>

#include "Actor.h"
#include "Enemy.h"
#include "UI.h"

// this class governs the whole combat of the game
// the sequence goes as follows:
// 
// 1. player picks and activates a number of cards in his hands, in his discretion, so long as their resources are provided
// 2, player then selects a move to counter enemy's move
// 3. if a move is selected then player is asked whether they'd like to finish their turn
// 4. once player finishes their turn, moves are resolved, in order of each move's speed 
// 5. but if the moves have the same speed, then they are resolved simultaneously
// 6. check if one of battlers is defeated, and if not, continue the loop
//

enum class BattleState
{
	IDLE,
	PAUSE,
	DETERMINENEMYMOVES,
	CHOOSINGCARD,
	HASSELECTEDCARD,
	CHOOSINGMOVE,
	HASSELECTEDMOVE,
	RESOLVEMOVES,
	ENDBATTLE
};

class BattleSystem
{
protected:
	int MoveIndex = 0;
	Actor& Battler;
	Enemy& EnemyinBattle;
	//Moves* SelectedMove;
	//vector <Moves*> EnemyMovesArray;
	vector <int> EnemyMoveOrder;
	BattleState CurrentState = BattleState::DETERMINENEMYMOVES;

	EffectConditionType BattlerTempEffectState = EffectConditionType::None;
	EffectConditionType EnemyTempEffectState = EffectConditionType::None;
public:
	BattleSystem(Actor& inBattler, Enemy& inEnemy)
		:Battler(inBattler), EnemyinBattle(inEnemy)
	{
		EnterBattleState();
	}

	char GetInput();
	void EndBattle();
	bool YesOrNO(bool popMessage = false);

	void EnterBattleState();
	void DetermineEnemyMoves();
	void ChoosingCard();
	void ChoosingMove();
	void HasSelectedMove();
	void ResolveMoves();

	void CalculateMoveValue(Actor& inActor, Moves* inMove, int inValue);
};

