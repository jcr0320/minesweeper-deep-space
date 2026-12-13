#include "game.h"   // 引入头文件

// 打印菜单
void menu()
{
    printf("===== 扫雷 =====\n");
    printf("1. 开始游戏\n");
    printf("0. 退出\n");
    printf("请选择：");
}

int main()
{
    int choose; // 保存玩家菜单选择
    srand((unsigned int)time(NULL)); // 设置随机数种子，保证每次地雷位置不一样
    do
    {
        menu();                  // 打印菜单
        scanf("%d", &choose);    // 读取选择
        switch (choose)
        {
        case 1:
            game();               // 选择1，开始一局扫雷
            break;
        case 0:
            printf("退出游戏\n"); // 选择0，退出
            break;
        default:
            printf("输入错误，请重新选择！\n"); // 其他数字提示错误
            break;
        }
    } while (choose != 0); // 不是0就一直循环菜单
    return 0;
}

