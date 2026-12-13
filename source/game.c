#include "game.h"   // 引入自己写的头文件

// 初始化棋盘：全部填充成字符 set
void InitBoard(char board[ROWS][COLS], int rows, int cols, char set)
{
    int i;   // 行循环变量
    int j;   // 列循环变量

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            board[i][j] = set;  // 每个格子都设为指定字符
        }
    }
}

// 随机布置地雷
void SetMine(char board[ROWS][COLS], int row, int col)
{
    int count = 0;  // 已放地雷数量
    int x;          // 随机行坐标
    int y;          // 随机列坐标

    while (count < EASY_COUNT)
    {
        x = rand() % row + 1;  // 生成 1~row 的随机坐标
        y = rand() % col + 1;  // 生成 1~col 的随机坐标

        if (board[x][y] != '1') // 如果这里还不是地雷
        {
            board[x][y] = '1';  // 放雷
            count++;            // 雷数加 1
        }
    }
}

// 打印棋盘
void DisplayBoard(char board[ROWS][COLS], int row, int col)
{
    int i;   // 行循环变量
    int j;   // 列循环变量

    printf("-----扫雷-----\n");

    // 打印列号
    for (j = 0; j <= col; j++)
    {
        printf("%d ", j);
    }
    printf("\n");

    // 打印每行
    for (i = 1; i <= row; i++)
    {
        printf("%d ", i);  // 打印行号

        for (j = 1; j <= col; j++)
        {
            printf("%c ", board[i][j]);  // 打印每个格子内容
        }

        printf("\n");
    }
}

// 统计 (x,y) 周围 8 格的地雷数量
int GetMineCount(char mine[ROWS][COLS], int x, int y)
{
    return mine[x-1][y-1] + mine[x-1][y] + mine[x-1][y+1]
         + mine[x][y-1]                 + mine[x][y+1]
         + mine[x+1][y-1] + mine[x+1][y] + mine[x+1][y+1] - 8 * '0';
}

// 自动展开空白区域：如果当前格子周围没雷，就继续显示周围 8 格
void ExpandBlank(char mine[ROWS][COLS], char show[ROWS][COLS], int x, int y, int row, int col)
{
    int i;   // 周围行偏移
    int j;   // 周围列偏移
    int nx;  // 周围格子坐标
    int ny;  // 周围格子坐标
    int cnt; // 周围雷数

    // 先处理当前格子：计算雷数并显示
    cnt = GetMineCount(mine, x, y);
    if (cnt > 0)
    {
        show[x][y] = cnt + '0';  // 有雷数，显示数字
        return;                 // 不再继续扩散
    }

    show[x][y] = '0';  // 周围没雷，显示 0

    // 遍历周围 8 个格子
    for (i = -1; i <= 1; i++)
    {
        for (j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
            {
                continue;  // 跳过自己
            }

            nx = x + i;  // 周围格子横坐标
            ny = y + j;  // 周围格子纵坐标

            // 判断是否在有效游戏范围内，并且还没翻开
            if (nx >= 1 && nx <= row && ny >= 1 && ny <= col && show[nx][ny] == '*')
            {
                ExpandBlank(mine, show, nx, ny, row, col);  // 递归继续展开
            }
        }
    }
}

// 排雷主逻辑
void FindMine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int count)
{
    int x, y;               // 玩家输入坐标
    int win = 0;            // 已成功翻开的安全格子数
    int i, j;               // 循环变量
    int ret;                // 周围雷数

    while (win < row * col - EASY_COUNT)
    {
        printf("请输入排查坐标：");
        scanf("%d %d", &x, &y);

        // 判断坐标是否合法
        if (x < 1 || x > row || y < 1 || y > col)
        {
            printf("坐标非法！重新输入\n");
            continue;
        }

        // 踩到雷
        if (mine[x][y] == '1')
        {
            printf("踩到雷了！游戏结束！\n");
            DisplayBoard(mine, row, col);
            break;
        }

        // 没踩到雷，但该位置已经翻开过
        if (show[x][y] != '*')
        {
            printf("这个位置已经扫过啦！\n");
            continue;
        }

        // 没踩雷，也没翻开过，开始处理
        ret = GetMineCount(mine, x, y);

        if (ret > 0)
        {
            // 周围有雷，只显示当前格子数字
            show[x][y] = ret + '0';
            DisplayBoard(show, row, col);
        }
        else
        {
            // 周围没雷，自动展开一大片
            ExpandBlank(mine, show, x, y, row, col);
            DisplayBoard(show, row, col);
        }

        // 重新统计已经翻开的安全格子数量
        win = 0;
        for (i = 1; i <= row; i++)
        {
            for (j = 1; j <= col; j++)
            {
                if (show[i][j] != '*')
                {
                    win++;
                }
            }
        }
    }

    // 全部安全格子翻开，胜利
    if (win == row * col - EASY_COUNT)
    {
        printf("恭喜你，排雷成功！\n");
        DisplayBoard(mine, row, col);
    }
}

// 一局游戏完整流程
void game()
{
    char mine[ROWS][COLS];  // 存地雷信息
    char show[ROWS][COLS];  // 给玩家看的棋盘

    InitBoard(mine, ROWS, COLS, '0');  // 雷棋盘初始化为 '0'
    InitBoard(show, ROWS, COLS, '*');  // 显示棋盘初始化为 '*'

    SetMine(mine, ROW, COL);           // 布置地雷
    DisplayBoard(show, ROW, COL);      // 打印初始棋盘

    FindMine(mine, show, ROW, COL, EASY_COUNT);  // 开始排雷
}

