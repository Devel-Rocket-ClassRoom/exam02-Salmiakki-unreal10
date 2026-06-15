#include <iostream>
#include <fstream>
#include <stdio.h>
#include "Actor.h"
#include "Player.h"
#include "Enemy.h"
#include "UI.h"
#include "BattleSystem.h"
#include "Position.h"
#include "CMDGame.h"

struct Map {
	int Width = 1;
	int Height = 1;
	int* MapStructure = nullptr;

	Map() = default;
};

char GetInput()
{
    char input;
    input = _getch();
    return input;
}
// 맵파일 열기
string OpenMapData()
{
    string FilePath = ".\\Data\\MapData.txt";	// .은 현재 워킹 폴더 (기본적으로 파일이 실행되는 곳)
    std::ifstream InputFile(FilePath);	//입력용 파일 스트림 만들기
    // - 파일을 불러와서 저장은 이름과 돈을 출력하기
    string Output = "0";
    if (InputFile.is_open())
    {
        string FileTxt
        {
            (std::istreambuf_iterator<char>(InputFile)),
            (std::istreambuf_iterator<char>())
        };

        const string Content = FileTxt;
        Output = Content;
    }
    else
    {
        // 파일이 없거나 다른 이유로 열리지 않았다.
        printf("파일을 열 수 없습니다.\n");
    }
    return Output;
}
// 맵데이터 불러오기
Map* LoadMapData(string Content)
{
    Map* LeMaze = new Map;
    size_t Pos = Content.find(',');
    size_t temp = 0;
    string Word = Content.substr(temp, Pos - temp);
    //printf("파일 내용: \n%d\n",atoi(Word.c_str()));

    temp = Pos + 1;
    Pos = Content.find('\n', Pos + 1);
    int Width = atoi(Word.c_str());
    Word = Content.substr(temp, Pos - temp);
    int Height = atoi(Word.c_str());
    LeMaze->MapStructure = new int[Height * Width];
    LeMaze->Width = Width;
    LeMaze->Height = Height;

    for (int i = 0; i < Height; i++)
    {
        for (int j = 0; j < Width; j++)
        {
            bool LineShift = j > Width - 2 ?
                true : false;

            temp = Pos + 1;

            Pos = Content.find(LineShift ?
                '\n' : ',', Pos + 1);

            Word = Content.substr(temp, Pos - temp);
            LeMaze->MapStructure[i * Width + j] = atoi(Word.c_str());
            printf("%d,", LeMaze->MapStructure[i * Width + j]);
            LineShift = false;
        }
        printf("\n");

    }
    return LeMaze;
}


Position FindPlayer(Map& Maze, bool Spawn)
{
    Position PlayerLoc(0, 0);
    for (int i = 0; i < Maze.Height; i++)
    {
        for (int j = 0; j < Maze.Width; j++)
        {
            if (Spawn == true)
            {
                if (Maze.MapStructure[i * Maze.Width + j] == 2)
                {
                    PlayerLoc.X = j;
                    PlayerLoc.Y = i;
                }
            }
            else
            {
                if (Maze.MapStructure[i * Maze.Width + j] == 4)
                {
                    PlayerLoc.X = j;
                    PlayerLoc.Y = i;
                }
            }
        }
    }
    Maze.MapStructure[PlayerLoc.Y * Maze.Width + PlayerLoc.X] = 4;
    return PlayerLoc;
}

// 월드 출력
void PrintWorld(const Map& Maze, int& EndX, int& EndY)
{
    for (int i = 0; i < Maze.Height; i++)
    {
        for (int j = 0; j < Maze.Width; j++)
        {
            switch (Maze.MapStructure[i * Maze.Width + j])
            {
            case 1:
                printf("# ");
                break;
            case 0:
                printf(". ");
                break;
            case 2:
                printf("S ");
                break;
            case 3:
                printf("E ");
                EndY = i;
                EndX = j;
                break;
            case 4:
                printf("P ");
                break;
            }
        }
        printf("\n");
    }
}

// 이동 키 체크
void CheckMovement(char Input, int& newx, int& newy)
{
    switch (Input)
    {
    case 'w': case'W':
        newy--;
        break;
    case 's': case'S':
        newy++;
        break;
    case 'a': case'A':
        newx--;
        break;
    case 'd': case 'D':
        newx++;
        break;
    }
}



void CMDGame_Run()
{
    Screen::HideCursor();
    int Seed = (unsigned int)time(0);
    srand(Seed);

    Map* Maze = (LoadMapData(OpenMapData()));               // 맵 데이터를 불러온다.

    Position PlayerPos = FindPlayer(*Maze, true);                // 맵을 순회해서 플레이어 위치를 찾는다. 찾았으면 변수에 저장
    Position End(-1, -1);                                   // 도착점 위치

    const int MazeHeight = (*Maze).Height;                  // 맵 높이
    const int MazeWidth = (*Maze).Width;                    // 맵 너비
    const int EncounterRate = 20;                           // 적 조우 확률
                                                 // 플레이어 인스턴스 생성
    Player o_Player;
    

    while (true)
    {

        system("cls");
        // 맵 생성
        PrintWorld(*Maze, End.X, End.Y);
        //플레이어 위치 변수
        PlayerPos = FindPlayer(*Maze, false);


        printf("이동 : w, a, s, d     확인 : z      취소: x");

        if ((*Maze).MapStructure[End.Y * MazeWidth + End.X] == 4)
        {
            printf("축하합니다! 게임을 클리어했습니다!\n");
            break;
        }

        Position NewPlayerPos(PlayerPos.X, PlayerPos.Y);

        CheckMovement(GetInput(), NewPlayerPos.X, NewPlayerPos.Y);
        //Proceed();
        // 이동하려는 위치가 벽이거나 맵의 경계가 아니라면
        system("cls");
        if (
            ((*Maze).MapStructure[NewPlayerPos.Y * MazeWidth + NewPlayerPos.X] != 1) &&
            (NewPlayerPos.X < MazeWidth) &&
            (NewPlayerPos.X >= 0) &&
            (NewPlayerPos.Y < MazeHeight) &&
            (NewPlayerPos.Y >= 0)
            )
        {
            int temp = (*Maze).MapStructure[NewPlayerPos.Y * MazeWidth + NewPlayerPos.X];    // 임시 변수에 이동할 위치 저장

            (*Maze).MapStructure[NewPlayerPos.Y * MazeWidth + NewPlayerPos.X] = 4;           // 이동할 위치에 플레이어(4)를 넣는다
            (*Maze).MapStructure[PlayerPos.Y * MazeWidth + PlayerPos.X] = 0;                 // 플레이어 원래 위치를 (0)으로 초기화

            if (temp == 0)
            {
                int prob = rand() % 100;
                if (prob < EncounterRate)       //EncounterRAte보다 작은 수가 나오면 전투발생
                {
                    int RNG = rand() % 4;
                    Enemy o_Enemy(RNG);
                    BattleScene(o_Player, o_Enemy);

                }
            }
        }
        if (o_Player.GetHealth() <= 0)
        {
            printf("게임오버!\n");
            break;
        }

    }
    delete Maze->MapStructure;
    delete Maze;
    Maze = nullptr;
}

void BattleScene(Actor& inBattler, Enemy& inEnemy)
{


    BattleSystem a = BattleSystem(inBattler, inEnemy);

}