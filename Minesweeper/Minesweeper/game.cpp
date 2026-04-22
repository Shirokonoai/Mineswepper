#define _CRT_SECURE_NO_WARNINGS
#include "game.h"

void Initial(char boarder[ROWS][COLS], int row, int col, char set)
{
	int i, j;
	for (i = 1; i <= row; i++)
	{
		for (j = 1; j <= col; j++)
		{
			boarder[i][j] = set;
		}
	}
}

void Display(char boarder[ROWS][COLS], int row, int col)
{
	int i, j;

	printf("%d ", 0);
	for (j = 1; j <= col; j++)
	{
		printf("%d ", j);
	}
	printf("\n");

	for (i = 1; i <= row; i++)
	{
		printf("%d ", i);
		for (j = 1; j <= col; j++)
		{
			printf("%c ", boarder[i][j]);
		}
		printf("\n");
	}
}

void LayMine(char boarder[ROWS][COLS], int row, int col)
{
	int count = EasyCount; int x, y;
	while (count)
	{
		x = rand() % 9 + 1;
		y = rand() % 9 + 1;
		if (boarder[x][y] == '0')
		{
			boarder[x][y] = '1';
			count--;
		}
	}
}

int get_mine_count(char mine[ROWS][COLS], int x, int y)
{
	int i, j;
	int count = 0;
	for (i = -1; i <= 1; i++)
	{
		for (j = -1; j <= 1; j++)
		{
			if (mine[x + i][y + j] == '1')
				count++;
		}
	}
	return count;
}

void Link(char mine[ROWS][COLS], char show[ROWS][COLS], int x, int y, int row, int col)
{
	if (x < 1 || x>row || y<1 || y>col) return;
	if (show[x][y] != '*') return;

	int i, j, count;
	count = get_mine_count(mine, x, y);
	show[x][y] = count + '0';
	if (count == 0)
	{
		for (i = -1; i <= 1; i++)
		{
			for (j = -1; j <= 1; j++)
			{
				Link(mine, show, x + i, y + j, row, col);
			}
		}
	}
}

void ClearMine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col)
{
	int x, y;
	printf("请输入坐标>");
	scanf("%d %d", &x, &y);
	while (1)
	{
		if (x >= 1 && x <= row && y >= 1 && y <= col)
		{
			if (show[x][y] != '*')
			{
				printf("该坐标已使用，请重新输入>");
				scanf("%d %d", &x, &y);
			}
			if (mine[x][y] == '1')
			{
				printf("Game Over!\n");
				mine[x][y] = '#';
				Display(mine, row, col);
				return;
			}
			else
			{
				Link(mine, show, x, y, row, col);
				//Display(show, row, col);
				break;
			}
		}
		else
		{
			printf("坐标非法，重新输入>");
			scanf("%d %d", &x, &y);
		}
	}
}

int Judgement(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col)
{
	int i, j, count=0;
	for (i = 1; i <= row; i++)
	{
		for (j = 1; j <= col; j++)
		{
			if (mine[i][j] == '#')
				return -1;
			if (show[i][j] == '*')
				count++;
		}
	}
	if (count == EasyCount)
		return 1;
	else
		return 0;
}