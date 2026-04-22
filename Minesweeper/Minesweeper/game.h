#pragma once
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define EasyCount 10
#define ROW 9
#define COL 9

#define ROWS ROW+2
#define COLS COL+2

void Initial(char boarder[ROWS][COLS], int row, int col, char set);

void Display(char boarder[ROWS][COLS], int row, int col);

void LayMine(char boarder[ROWS][COLS], int row, int col);

void ClearMine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col);

int get_mine_count(char mine[ROWS][COLS], int x, int y);

void Link(char mine[ROWS][COLS], char show[ROWS][COLS], int x, int y, int row, int col);

int Judgement(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col);