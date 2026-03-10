#define _CRT_SECURE_NO_WARNINGS 1
#include "game.h"
int main() {
	int Select = 0;
	while (Select != 10) {
		PrintSelectMenu();
		char StrtoSelect[400];
		scanf("%s", StrtoSelect);
		while (getchar() != '\n') {

		}
		if (isnumber(StrtoSelect)) {
			Select = (int)strtol(StrtoSelect, NULL, 10);
		}
		switch (Select) {
		case 1: {
			TTTGame1(5, ROW, COL);
			break;
		}
		case 2: {
			TTTGame2(5, ROW, COL, 1);
			break;
		}
		case 3: {
			TTTGame3(8, ROW, COL, 1);
			break;
		}
		case 10: {
			printf("正在退出。。。");
			break;
		}
		default: {
			printf("输入错误！\n");
			break;
		}
		}
	}
	
	return 0;
}