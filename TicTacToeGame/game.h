#pragma once
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#define ROW 30
#define COL 30
typedef struct DownPos {
	int x;
	int y;
}DownPos;
int random_randint(int x, int y);
short isnumber(char* str);
void PrintSelectMenu();
void Initarr(char arr[ROW][COL], int row, int col);
void PrintTable(char arr[ROW][COL], int row, int col);
void GetPos(char arr[ROW][COL], DownPos* Pos, int row, int col);
void ComputerGetPos(char arr[ROW][COL], DownPos* Pos, int row, int col, int sleep);
void InitDirectPos(DownPos DirectPos[3][3]);
int CalLength(char arr[ROW][COL], int x, int y, int row, int col, DownPos DirectPos, char playchar);
short HasWon(int wonlength, char arr[ROW][COL], int x, int y, int row, int col, char playchar);
short notDraw(char arr[ROW][COL], int row, int col);
void TTTGame1(int wonlength, int row, int col);
void TTTGame2(int wonlength, int row, int col, int sleep);
void TTTGame3(int wonlength, int row, int col, int sleep);