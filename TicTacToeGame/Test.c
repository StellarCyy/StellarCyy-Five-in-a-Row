#define _CRT_SECURE_NO_WARNINGS 1
#include "game.h"
int main() {
	int Select = 0;
	void(*GameWay[3])(int, int, int, int) = { TTTGame1,TTTGame2,TTTGame3 };
	while (Select != 10) {
		PrintSelectMenu();
		Select = GetUserRightInt();
		if (Select >= 1 && Select <= 3) {
			GameSettings set;
			GetInitalSettings(&set, Select);
			GameWay[Select - 1](set.wonlength, set.row, set.col, set.sleep);
		}
		else if (Select == 10) {
			printf("正在退出\n");
		}
		else {
			printf("选择错误\n");
		}
	}
	return 0;
}