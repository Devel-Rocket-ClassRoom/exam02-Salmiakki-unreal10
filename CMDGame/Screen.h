#pragma once
#include "Actor.h"
#include "Enemy.h"
#include "ConsoleUtils.h"
#include <iostream>
#include <functional>


static string cursor = "#>";
static vector <string> space = { " " };
static vector <string> defaultscreen(30, string(120, ' '));

class Screen
{
public:
	static void RenderLines(short x, short y, vector<string> inLines)
	{
		Go2XY(0, 0);
		for (size_t i = 0; i < inLines.size(); i++)
		{
			Go2XY(x, y + static_cast<short>(i));
			cout << inLines[i];
		}
	}
	static void RenderALine(short x, short y, string inLine)
	{
		Go2XY(x, y);
		cout << inLine;
		Go2XY(0, 0);
	}
	static void ResetScreen()
	{
		Go2XY(0, 0);
		Screen::RenderLines(0, 0, defaultscreen);
	}
	static void HideCursor()
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		CONSOLE_CURSOR_INFO cursorInfo;
		GetConsoleCursorInfo(hConsole, &cursorInfo);

		cursorInfo.bVisible = FALSE;
		SetConsoleCursorInfo(hConsole, &cursorInfo);
	}

	//Return Color Escape Sequence
	static string Text2Default()
	{
		return "\033[0m";
	}
	static string Text2Green()
	{
		return "\033[32m";
	}
	static string Text2Red()
	{
		return "\033[31m";
	}
	static string Text2Yellow()
	{
		return "\033[33m";
	}
	static string Text2Black()
	{
		return "\033[40m";
	}
	static string MakeTextBold()
	{
		return "\033[1;97m";
	}
	static void FlashString(short x, short y, string inString)
	{
		for (int i = 0; i < 3; i++)
		{
			RenderALine(x, y, Text2Red() + inString + Text2Default());
		}
		Sleep(50);
		RenderALine(x, y, inString);
		Sleep(50);
	}
	/*static void FlashVectorString(short x, short y, const vector<string>& inString)
	{
		for (int i = 0; i < 6; i++)
		{
			Sleep(60);
			RenderALine(x, y, Text2Red());
			RenderLines(x, y, inString );
			RenderALine(x, y+inString.size(), Text2Default());
			Sleep(60);
			RenderLines(x, y, inString);

		}
		
	}*/
	
};

