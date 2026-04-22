#define _CRT_SECURE_NO_WARNINGS
#include "game.h"

void meanu()
{
	printf("***************\n");
	printf("****1. play****\n");
	printf("****0. exit****\n");
	printf("***************\n");
}


void game()
{
	char mine[ROWS][COLS] = { 0 }, show[ROWS][COLS] = { 0 };
	Initial(mine, ROW, COL, '0');
	Initial(show, ROW, COL, '*');
	LayMine(mine, ROW, COL);

	while (1) 
	{
		printf("\n");
		Display(show, ROW, COL);
		ClearMine(mine, show, ROW, COL);
		int jud = Judgement(mine, show, ROW, COL);
		if (jud == 0)
		{
			continue;
		}
		else if (jud == -1)
			break;
		else
		{
			printf("Congratulations! You're WINNER!");
			break;
		}
	}
}

int main()
{
	srand((unsigned int)time(NULL));
	int input;
	do
	{
		printf("是否游玩>\n");
		meanu();
		scanf("%d", &input);
		switch (input)
		{
		case 0: printf("退出游戏\n"); break;
		case 1: printf("开始游戏\n"); game(); break;
		default: printf("输入格式错误\n");
		}
	} while (input);

	return 0;
}