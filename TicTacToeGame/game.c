#define _CRT_SECURE_NO_WARNINGS 1
#include "game.h"
int random_randint(int x, int y) {
	static short HasInitRandom = 0;
	if (!HasInitRandom) {
		srand((unsigned int)time(NULL));
		HasInitRandom = 1;
	}
	if (y - x + 1 >= 32767 || x > y) {
		printf("随机函数出错！");
	}
	return rand() % (y - x + 1) + x;
}
short isnumber(char* str) {
	if (strlen(str) <= 10 && strlen(str) > 0) {
		for (int i = 0; i < strlen(str); i++) {
			if (str[i] < '0' || str[i]>'9') {
				return 0;
			}
		}
		return 1;
	}
	else {
		return 0;
	}
}
void PrintSelectMenu() {
	printf("***********************\n");
	printf("*** 1.开始游戏(PVP)  ***\n");
	printf("*** 2.开始游戏(PVE)  ***\n");
	printf("*** 3.开始游戏(EVE)  ***\n");
	printf("*** 10.关闭游戏      ***\n");
	printf("***********************\n");
	printf("请输入选择（1或2）:");
}
void Initarr(char arr[ROW][COL], int row, int col) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			arr[i][j] = ' ';
		}
	}
}
void PrintTable(char arr[ROW][COL], int row, int col) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			printf(" %c ", arr[i][j]);
			if (j < col - 1) {
				printf("|");
			}
		}
		printf("\n");
		if (i < row - 1) {
			for (int j = 0; j < col; j++) {
				printf("---");
				if (j < col - 1) {
					printf("|");
				}
			}
			printf("\n");
		}
	}
}
void GetPos(char arr[ROW][COL], DownPos* Pos, int row, int col) {
	int x = 0, y = 0;
	while (1) {
		while (1) {
			printf("请输入行(1-%d)：\n", row);
			char StrtoX[400];
			scanf("%s", StrtoX);
			while (getchar() != '\n') {

			}
			if (isnumber(StrtoX)) {
				x = (int)strtol(StrtoX, NULL, 10);
				if (x >= 1 && x <= row) {
					break;
				}
				else {
					printf("输入位置有误，请重新输入！\n");
				}
			}
			else {
				printf("输入有误，请重新输入！\n");
			}

		}
		while (1) {
			printf("请输入列(1-%d)：\n", col);
			char StrtoY[400];
			scanf("%s", StrtoY);
			while (getchar() != '\n') {

			}
			if (isnumber(StrtoY)) {
				y = (int)strtol(StrtoY, NULL, 10);
				if (y >= 1 && y <= col) {
					break;
				}
				else {
					printf("输入位置有误，请重新输入！\n");
				}
			}
			else {
				printf("输入有误，请重新输入！\n");
			}
		}
		if (arr[x - 1][y - 1] == ' ') {
			break;
		}
		else {
			printf("目标位置已有落子！\n");
		}
	}
	Pos->x = x - 1;
	Pos->y = y - 1;
}
void ComputerGetPos(char arr[ROW][COL], DownPos* Pos, int row, int col, int sleep) {
	int x = 0, y = 0;
	while (1) {
		x = random_randint(1, row);
		y = random_randint(1, col);
		if (arr[x - 1][y - 1] == ' ') {
			break;
		}
	}
	Pos->x = x - 1;
	Pos->y = y - 1;
	Sleep(sleep);
}
void InitDirectPos(DownPos DirectPos[3][3]) {
	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			if (i == 0 && j == 0) {
				continue;
			}
			DirectPos[i + 1][j + 1].x = i;
			DirectPos[i + 1][j + 1].y = j;
		}
	}
}
int CalLength(char arr[ROW][COL], int x, int y, int row, int col, DownPos DirectPos, char playchar) {
	if (x < 0 || y < 0 || x >= row || y >= col) {
		return 0;
	}
	if (arr[x][y] == ' ') {
		return 0;
	}
	if(arr[x][y] == playchar) {
		return 1 + CalLength(arr, x + DirectPos.x, y + DirectPos.y, row, col, DirectPos, playchar);
	}
	else {
		return 0;
	}
}
short HasWon(int wonlength, char arr[ROW][COL], int x, int y, int row, int col, char playchar) {
	DownPos DirectPos[3][3];
	InitDirectPos(DirectPos);
	if (CalLength(arr, x, y, row, col, DirectPos[0][0], playchar) + CalLength(arr, x, y, row, col, DirectPos[2][2], playchar) - 1 >= wonlength) {
		return 1;
	}
	else if (CalLength(arr, x, y, row, col, DirectPos[0][1], playchar) + CalLength(arr, x, y, row, col, DirectPos[2][1], playchar) - 1 >= wonlength) {
		return 1;
	}
	else if (CalLength(arr, x, y, row, col, DirectPos[0][2], playchar) + CalLength(arr, x, y, row, col, DirectPos[2][0], playchar) - 1 >= wonlength) {
		return 1;
	}
	else if (CalLength(arr, x, y, row, col, DirectPos[1][0], playchar) + CalLength(arr, x, y, row, col, DirectPos[1][2], playchar) - 1 >= wonlength) {
		return 1;
	}
	else {
		return 0;
	}
}
short notDraw(char arr[ROW][COL], int row, int col) {
	short flag = 0;
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			if (arr[i][j] == ' ') {
				flag = 1;
			}
		}

	}
	return flag;
}
void TTTGame1(int wonlength, int row, int col) {
	char arr[ROW][COL];
	Initarr(arr, row, col);
	int GameRound = 1;
	DownPos Pos;
	PrintTable(arr, row, col);
	while (1) {
		printf("第%d轮\n", GameRound);
		printf("先手下\n");
		GetPos(arr, &Pos, row, col);
		arr[Pos.x][Pos.y] = 'o';
		PrintTable(arr, row, col);
		if (HasWon(wonlength, arr, Pos.x, Pos.y, row, col, 'o')) {
			printf("游戏结束，先手胜！\n");
			break;
		}
		if (!notDraw(arr, row, col)) {
			printf("和棋，游戏结束！\n");
			break;
		}
		printf("后手下\n");
		GetPos(arr, &Pos, row, col);
		arr[Pos.x][Pos.y] = 'x';
		PrintTable(arr, row, col);
		if (HasWon(wonlength, arr, Pos.x, Pos.y, row, col, 'x')) {
			printf("游戏结束，后手胜！\n");
			break;
		}
		if (notDraw(arr, row, col)) {
			GameRound++;
		}
		else {
			printf("和棋，游戏结束！\n");
			break;
		}
	}
}
void TTTGame2(int wonlength, int row, int col, int sleep) {
	printf("正在开发!");
}
void TTTGame3(int wonlength, int row, int col, int sleep) {
	char arr[ROW][COL];
	Initarr(arr, row, col);
	int GameRound = 1;
	DownPos Pos;
	PrintTable(arr, row, col);
	while (1) {
		printf("第%d轮\n", GameRound);
		printf("先手下\n");
		ComputerGetPos(arr, &Pos, row, col, sleep);
		arr[Pos.x][Pos.y] = 'o';
		PrintTable(arr, row, col);
		if (HasWon(wonlength, arr, Pos.x, Pos.y, row, col, 'o')) {
			printf("游戏结束，先手胜！\n");
			break;
		}
		if (!notDraw(arr, row, col)) {
			printf("和棋，游戏结束！\n");
			break;
		}
		printf("后手下\n");
		ComputerGetPos(arr, &Pos, row, col, sleep);
		arr[Pos.x][Pos.y] = 'x';
		PrintTable(arr, row, col);
		if (HasWon(wonlength, arr, Pos.x, Pos.y, row, col, 'x')) {
			printf("游戏结束，后手胜！\n");
			break;
		}
		if (notDraw(arr, row, col)) {
			GameRound++;
		}
		else {
			printf("和棋，游戏结束！\n");
			break;
		}
	}
}