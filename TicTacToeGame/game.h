#pragma once
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <time.h>
#include <assert.h>
typedef struct DownPos {
	int x;
	int y;
}DownPos;
typedef struct ChessBoard {
	char* ChessBoardBegin;
	char** ChessBoardUse;
}ChessBoard;
typedef struct GameSettings {
	int wonlength;
	int row;
	int col;
	int sleep;
}GameSettings;
int random_randint(int x, int y);
short isnumber(char* str);
int GetUserRightInt();
void PrintSelectMenu();
void GetInitalSettings(GameSettings* set, int Select);
ChessBoard CreateChessBoard(int row, int col);
void EndGame(ChessBoard ChessBoardtoDel);
void PrintTable(char** arr, int row, int col);
void GetPos(char** arr, DownPos* Pos, int row, int col);
void ComputerGetPos(char** arr, DownPos* Pos, int row, int col, int sleep);
void InitDirectPos(DownPos DirectPos[3][3]);
int CalLength(char** arr, int x, int y, int row, int col, DownPos DirectPos, char playchar);
short HasWon(int wonlength, char** arr, int x, int y, int row, int col, char playchar);
short notDraw(char** arr, int row, int col);
void TTTGame1(int wonlength, int row, int col, int sleep);
void TTTGame2(int wonlength, int row, int col, int sleep);
void TTTGame3(int wonlength, int row, int col, int sleep);