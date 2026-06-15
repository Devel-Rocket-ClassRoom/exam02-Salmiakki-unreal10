#include "UI.h"

int UI::UIElements = CURSOR | BATTLEUI | ENEMY;

short UI::CursorX = 0;				short UI::CursorY = 0;
short UI::MovesX = 32;				short UI::MovesY = 10;
short UI::YesOrNoX = 52;			short UI::YesOrNoY = 5;
short UI::ToolTipX = 47;			short UI::ToolTipY = 24;
short UI::MoveSelectedX = 0;		short UI::MoveSelectedY = 0;
short UI::BattlerStatusX = 1;		short UI::BattlerStatusY = 25;
short UI::EnemyStatusX = 59;		short UI::EnemyStatusY = 2;

void UI::ShowUI(Actor& Battler, Enemy& inEnemy, int i, int j)
{
	Screen::ResetScreen();
	if ((UIElements & ENEMY))
	{
		ShowEnemy(inEnemy);
	}
	if ((UIElements & BATTLEUI))
	{
		ShowBattleUI(Battler);
		ShowEnemyUI(inEnemy);
	}
	if ((UIElements & ASKENDTURN))
	{
		ShowMessage(49, 2, 0);
	}
	if ((UIElements & TOOLTIP) == TOOLTIP)
	{
		ShowToolTip();
	}
	if ((UIElements & MOVEDESCRIPTION))
	{
		ShowMoveDescription(Battler, i);
	}
	if ((UIElements & YESORNO))
	{
		ShowYesOrNo(j);
	}
	if ((UIElements & MOVESELECTED))
	{
		ShowMessage(MoveSelectedX, MoveSelectedY, 2);
		ShowMoveSelected(Battler, i);
	}
	if ((UIElements & CURSOR))
	{
		ShowtheCursor();
	}
	if ((UIElements & MOVES))
	{
		ShowMoves(Battler, i);
	}
}

void UI::ShowBattleUI(Actor& Battler)
{
	Screen::RenderLines(BattlerStatusX, BattlerStatusY, Battler.GetStatusLines());
}
void UI::ShowEnemyUI(Actor& Battler)
{
	Screen::RenderLines(EnemyStatusX, EnemyStatusY, Battler.GetStatusLines());
}
void UI::ShowMoves(Actor& Battler, int i)
{
	Screen::RenderLines(MovesX, MovesY, Battler.GetMovesLines(i));
}
void UI::ShowMessage(short x, short y, int index)
{
	Screen::RenderLines(x, y, MessagePiles[index]);
}
void UI::ShowToolTipMessage(short x, short y, string inString)
{
	Screen::RenderALine(UI::ToolTipX+x, UI::ToolTipY+y, inString);
}
void UI::ShowToolTip()
{
	Screen::RenderLines(ToolTipX, ToolTipY, MessagePiles[1]);
}
void UI::ShowMoveDescription(Actor& Battler, int i)
{
	Moves& HoveringMove = *Battler.GetPossessingMoves()[i];
	string SpeedMarker = "";
	for (int i = 0; i < HoveringMove.GetSpeed(); i++)
	{
		SpeedMarker += "✦ ";
	}
	Screen::RenderALine(ToolTipX + 1, ToolTipY + 1, HoveringMove.GetName() + HoveringMove.MoveTypeToString(HoveringMove.GetMoveType()) + " (Speed:" + to_string(HoveringMove.GetSpeed()) + ")" + SpeedMarker + " C/D: " + to_string(HoveringMove.GetCooldown()));
	Screen::RenderLines(ToolTipX + 1, ToolTipY + 2, space);
	Screen::RenderALine(ToolTipX + 1, ToolTipY + 3, HoveringMove.GetDescription());
}
void UI::ShowYesOrNo(int i)
{
	string TextColor0 = Screen::Text2Default();
	string TextColor1 = Screen::Text2Default();
	if (i)
	{
		TextColor1 = Screen::MakeTextBold();
	}
	else
	{
		TextColor0 = Screen::MakeTextBold();
	}
	Screen::RenderALine(YesOrNoX, YesOrNoY, TextColor0 + Yes + Screen::Text2Default());
	Screen::RenderALine(YesOrNoX+12, YesOrNoY, TextColor1 + No + Screen::Text2Default());
}
void UI::ShowMoveSelected(Actor& Battler, int i)
{
	Moves& SelectedMove = *Battler.GetPossessingMoves()[i];
	Screen::RenderALine(MoveSelectedX + 13, MoveSelectedY, SelectedMove.GetName());
}
void UI::ShowEnemy(Enemy& inEnemy)
{
	Screen::RenderLines(61, 5, *inEnemy.GetSprite());
}
//void UI::ShowEnemyMoveIcons(Enemy& inEnemy, const vector<int>& MoveOrder)
//{
//	int i = 0;
//	for (const int& Index : MoveOrder)
//	{
//		MoveTypes eachMoveType = inEnemy.GetPossessingMoves()[Index]->GetMoveType();
//		if (eachMoveType == MoveTypes::ATTACK)
//		{
//			Screen::RenderLines(100, 5 + i, AttackIcon);
//		}
//		if (eachMoveType == MoveTypes::DEFENSE)
//		{
//			Screen::RenderLines(100, 5 + i, DefenseIcon);
//		}
//		if (eachMoveType == MoveTypes::BUFF)
//		{
//			Screen::RenderLines(100, 5 + i, BuffIcon);
//		}
//		i += 2;
//	}
//}
void UI::ShowEnemyMoveIcons(Enemy& inEnemy, const vector<int>& MoveOrder)
{
	int l = 0;
	int i = 0;
	for (const int& Index : MoveOrder)
	{
		string eachMoveValue = inEnemy.GetAttackMoves()[Index]->GetName();
			//to_string(inEnemy.GetAttackMoves()[Index]->GetValue())+")";
		Screen::RenderLines(95-(i == MoveOrder.size()-1 ? 2 : 0), 3 + l, {"┌──────────────────┐", "  ✶ " + eachMoveValue +  (i == MoveOrder.size() - 1 ? "" : ""), "└──────────────────┘", "       ↑     "});

		i++;
		l += 3;
	}
}

void UI::SetCursorPos(short x, short y)
{
	CursorY = y;
	CursorX = x;
}
void UI::ShowtheCursor()
{
	Screen::RenderALine(CursorX, CursorY, cursor);
}

/*static void Deprecated_ErasetheCursor()
{
	Screen::RenderLines(CursorX, CursorY, space);
}*/
