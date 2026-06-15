#pragma once
#include<stdio.h>
#include<Windows.h>

//void Go2XY(int x, int y);

static void Go2XY(short x, short y) {
	COORD pos = { x,y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}