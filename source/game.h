#pragma once                // 防止头文件被重复包含
#include <stdio.h>          // 输入输出头文件，printf、scanf
#include <stdlib.h>         // 随机数rand、srand
#include <time.h>           // time()，用来给随机数种子

#define ROW 9               // 游戏可见棋盘行数
#define COL 9               // 游戏可见棋盘列数
#define ROWS (ROW + 2)      // 实际数组大小，外围多一圈方便统计雷数
#define COLS (COL + 2)
#define EASY_COUNT 10       // 地雷总数

void game();                                // 游戏整体流程函数
void InitBoard(char board[ROWS][COLS], int rows, int cols, char set);  // 初始化棋盘
void SetMine(char board[ROWS][COLS], int row, int col);                // 布置地雷
void DisplayBoard(char board[ROWS][COLS], int row, int col);           // 打印棋盘
void FindMine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int count); // 排雷逻辑
int GetMineCount(char mine[ROWS][COLS], int x, int y);                 // 统计周围地雷数量
void ExpandBlank(char mine[ROWS][COLS], char show[ROWS][COLS], int x, int y, int row, int col);

