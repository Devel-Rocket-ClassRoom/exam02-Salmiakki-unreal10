#pragma once
#include <iostream>
#include "Actor.h"
#include "Enemy.h"
#include "Screen.h"
//#include "Sprites.h"

enum What2Show 
{
	CURSOR			 = 1 << 0,
	BATTLEUI		 = 1 << 1,
	MOVES			 = 1 << 2,
	ASKENDTURN		 = 1 << 3,
	MOVEDESCRIPTION  = 1 << 4,
	TOOLTIP			 = 1 << 5,
	YESORNO			 = 1 << 6,
	MOVESELECTED	 = 1 << 7,
	ENEMY			 = 1 << 8,
};

class UI
{
public:
	static short CursorX;		static short CursorY;
	static short MovesX;		static short MovesY;
	static short YesOrNoX;		static short YesOrNoY;
	static short ToolTipX;		static short ToolTipY;
	static short MoveSelectedX;	static short MoveSelectedY;
	static short BattlerStatusX;static short BattlerStatusY;
	static short EnemyStatusX;	static short EnemyStatusY;

	static int UIElements;

	static void ShowUI(Actor& Battler, Enemy & inEnemy, int i = 0, int j = 0);

	static void ShowBattleUI(Actor& Battler);

	static void ShowEnemyUI(Actor& Battler);

	static void ShowMoves(Actor& Battler, int i = 0);

	static void ShowMessage(short x, short y, int index);

	static void ShowToolTipMessage(short x, short y, string inString);

	static void ShowToolTip();

	static void ShowMoveDescription(Actor& Battler, int i);

	static void ShowYesOrNo(int i);

	static void ShowMoveSelected(Actor& Battler, int i);

	static void ShowEnemy(Enemy & inEnemy);

	static void ShowEnemyMoveIcons(Enemy& inEnemy, const vector<int>& MoveOrder);

	static void SetCursorPos(short x, short y);

	static void ShowtheCursor();

};

//vector<string> EnemySprites[] =
//{
//	s_SkeletonSwordman, s_SkeletonArcher, s_Umamusume
//};

static vector<string> EndTurn = {
	"",
	"차례를 마치시겠습니까?"
};

static vector<string> MoveSelected = {
	"선택한 기술:"
};
static vector<string> CantMove = {
	"(은)는 움직일 수 없다."
};

static vector<string> ToolTip = {
"┌───────────────────────────────────────────────────────────┐",
"|						           |",
"|						           |",
"|						           |",
"|						           |",
"└───────────────────────────────────────────────────────────┘"
};

static vector<string> AttackIcon =
{

	"│† ATK│",

};
static vector<string> DefenseIcon =
{

	"│# DEF│",

};
static vector<string> BuffIcon =
{

	"│* BUF│",

};

static string Yes =
{
	"예"
};
static string No =
{
	"아니오"
};

static vector<string> MessagePiles[] = { EndTurn, ToolTip, MoveSelected, CantMove };

//static vector<string> EnemyMoveBox = {}
