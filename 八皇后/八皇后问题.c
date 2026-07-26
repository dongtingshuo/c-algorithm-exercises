/**
 * 课程设计：八皇后问题
 * 算法：回溯法 (Backtracking)
 *
 * 问题描述：在8×8棋盘上放置8个皇后，使其互不攻击
 * 要求：求出所有可能的解决方案并统计总数
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 8 // 棋盘大小 8×8

// 全局变量
int board[N];           // board[i]表示第i行皇后所在的列号
int solution_count = 0; // 解决方案计数器

/**
 * 检查在第row行第col列放置皇后是否安全
 * @param row: 当前行
 * @param col: 当前列
 * @return: true表示安全，false表示会被攻击
 */
bool is_safe(int row, int col)
{
    // 检查前面已放置的皇后是否与当前位置冲突
    for (int i = 0; i < row; i++)
    {
        // 检查列冲突：同一列已有皇后
        if (board[i] == col)
        {
            return false;
        }

        // 检查对角线冲突：主对角线和副对角线
        // 主对角线：行差等于列差
        // 副对角线：行差等于列差的相反数
        if (abs(board[i] - col) == abs(i - row))
        {
            return false;
        }
    }
    return true; // 位置安全
}

/**
 * 回溯求解八皇后问题
 * @param row: 当前处理的行号
 */
void solve_queens(int row)
{
    // 递归终止条件：所有8个皇后都已成功放置
    if (row == N)
    {
        solution_count++; // 解决方案数量加1
        printf("解决方案 %d: ", solution_count);
        for (int i = 0; i < N; i++)
        {
            printf("(%d,%d) ", i + 1, board[i] + 1);
        }
        printf("\n");
        return;
    }

    // 尝试在当前行的每一列放置皇后
    for (int col = 0; col < N; col++)
    {
        // 检查在(row, col)位置放置皇后是否安全
        if (is_safe(row, col))
        {
            board[row] = col;      // 放置皇后
            solve_queens(row + 1); // 递归处理下一行
        }
    }
}

/**
 * 主函数
 */
int main(void)
{
    printf("=== 八皇后问题求解程序 ===\n");
    printf("开始求解八皇后问题...\n\n");

    // 调用回溯算法求解
    solve_queens(0);

    printf("\n总共找到 %d 个解决方案\n", solution_count);

    return 0;
}
