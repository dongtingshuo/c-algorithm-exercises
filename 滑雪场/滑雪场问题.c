/**
 * 课程设计：滑雪场问题 - C语言实现（详细注释版）
 * 算法：动态规划 + 深度优先搜索(DFS) + 记忆化搜索
 *
 * 问题描述：
 * 在一个二维网格表示的滑雪场中，每个格子代表一个高度
 * 滑雪者可以从某点滑向上下左右相邻的点，当且仅当高度减小
 * 求最长滑雪路径的长度和具体路线
 */

#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100   // 定义最大滑雪场大小为100x100的常量
#define MAX_PATH 10000 // 定义最大路径长度为10000的常量

// 全局变量定义
int height[MAX_SIZE][MAX_SIZE]; // 滑雪场高度矩阵，存储每个位置的海拔高度
int dp[MAX_SIZE][MAX_SIZE];     // 动态规划数组，dp[i][j]表示从位置(i,j)开始的最长路径长度
int path[MAX_PATH][2];          // 存储最长路径的坐标序列，path[i][0]是第i个点的行坐标，path[i][1]是列坐标
int rows, cols, max_length;     // rows是行数，cols是列数，max_length是全局最长路径长度
int best_start_x, best_start_y; // 最长路径的起始位置坐标
int dx[] = {-1, 1, 0, 0};       // 行方向偏移量数组：上、下、左、右
int dy[] = {0, 0, -1, 1};       // 列方向偏移量数组：上、下、左、右

/**
 * 检查坐标是否在滑雪场范围内的函数
 * @param x: 待检查的行坐标
 * @param y: 待检查的列坐标
 * @return: 1表示坐标在有效范围内，0表示超出边界
 */
int is_valid(int x, int y)
{
    // 检查行坐标是否在[0, rows)范围内，且列坐标是否在[0, cols)范围内
    return x >= 0 && x < rows && y >= 0 && y < cols;
}

/**
 * 深度优先搜索 + 记忆化搜索函数
 * 计算从坐标(x,y)开始能滑行的最长路径长度
 * @param x: 当前位置的行坐标
 * @param y: 当前位置的列坐标
 * @return: 从该位置开始的最长滑行路径长度
 */
int dfs(int x, int y)
{
    // 记忆化搜索：如果dp[x][y]已经计算过（不等于-1），直接返回结果
    if (dp[x][y] != -1)
        return dp[x][y]; // 避免重复计算，提高算法效率

    dp[x][y] = 1; // 初始化当前位置的路径长度为1（至少包含当前点本身）

    // 尝试向四个方向（上、下、左、右）移动
    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i], ny = y + dy[i]; // 计算相邻位置的坐标
        // 检查相邻位置是否满足条件：1）在边界内 2）高度更低（可以滑下去）
        if (is_valid(nx, ny) && height[nx][ny] < height[x][y])
        {
            int new_length = 1 + dfs(nx, ny); // 递归计算从相邻位置开始的路径长度，加1表示包含当前位置
            if (new_length > dp[x][y])        // 如果找到更长的路径
            {
                dp[x][y] = new_length; // 更新当前位置的最长路径长度
            }
        }
    }
    return dp[x][y]; // 返回从(x,y)位置开始的最长路径长度
}

/**
 * 核心求解函数 - 找到滑雪场中的最长滑行路径
 * 遍历所有位置，计算每个位置开始的最长路径，找出全局最优解
 */
void solve(void)
{
    // 初始化动态规划数组，将所有元素设置为-1，表示尚未计算
    memset(dp, -1, sizeof(dp));
    max_length = 0; // 初始化全局最长路径长度为0

    // 双重循环遍历滑雪场的每一个位置
    for (int i = 0; i < rows; i++) // 遍历每一行
    {
        for (int j = 0; j < cols; j++) // 遍历每一列
        {
            int length = dfs(i, j);  // 调用DFS函数计算从位置(i,j)开始的最长路径长度
            if (length > max_length) // 如果当前路径长度超过了已知的最大值
            {
                max_length = length; // 更新全局最长路径长度
                best_start_x = i;    // 记录最优起始位置的行坐标
                best_start_y = j;    // 记录最优起始位置的列坐标
            }
        }
    }
}

/**
 * 构造最长路径的具体路线函数
 * 通过回溯的方式重建从起始位置到终点的完整滑行路径
 * @param x: 当前位置的行坐标
 * @param y: 当前位置的列坐标
 * @param target_length: 从当前位置开始应该达到的目标路径长度
 * @param depth: 当前在路径中的深度（第几个位置）
 */
void build_path(int x, int y, int target_length, int depth)
{
    path[depth][0] = x; // 将当前位置的行坐标存储到路径数组中
    path[depth][1] = y; // 将当前位置的列坐标存储到路径数组中

    // 递归终止条件：如果目标长度为1，说明已经到达路径的终点
    if (target_length == 1)
        return;

    // 寻找下一个符合条件的位置，继续构造路径
    for (int i = 0; i < 4; i++)               // 遍历四个方向
    {                                     
        int nx = x + dx[i], ny = y + dy[i]; // 计算相邻位置的坐标
        // 三个条件必须同时满足：
        // 1) 相邻位置在有效范围内
        // 2) 相邻位置的高度更低（符合滑雪规则）
        // 3) 相邻位置的dp值正好等于target_length-1（保证路径的正确性）
        if (is_valid(nx, ny) &&
            height[nx][ny] < height[x][y] &&
            dp[nx][ny] == target_length - 1)
        {
            // 递归调用，构造剩余的路径部分
            build_path(nx, ny, target_length - 1, depth + 1);
            return; // 找到一条有效路径后立即返回
        }
    }
}

/**
 * 主函数 - 程序的入口点
 * 负责数据输入、算法调用和结果输出
 */
int main(void)
{
    printf("=== 滑雪场问题求解 ===\n"); // 输出程序标题

    // 数据输入阶段
    printf("请输入行数和列数: "); // 提示用户输入滑雪场的维度
    if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || rows > MAX_SIZE ||
        cols <= 0 || cols > MAX_SIZE)
    {
        fprintf(stderr, "错误：行列数必须在 1 到 %d 之间。\n", MAX_SIZE);
        return 1;
    }

    printf("请输入高度矩阵:\n"); // 提示用户输入高度数据
    // 双重循环读取滑雪场的高度数据
    for (int i = 0; i < rows; i++) // 遍历每一行
    {
        for (int j = 0; j < cols; j++) // 遍历每一列
        {
            if (scanf("%d", &height[i][j]) != 1)
            {
                fprintf(stderr, "错误：高度矩阵数据不足或格式无效。\n");
                return 1;
            }
        }
    }

    // 算法求解阶段
    solve(); // 调用核心求解函数，计算最长滑行路径

    // 结果输出阶段
    printf("\n=== 求解结果 ===\n");               // 输出结果标题
    printf("最长滑雪路径长度: %d\n", max_length); // 输出最长路径的长度
    printf("起始位置: (%d,%d), 高度: %d\n",       // 输出最优起始位置和对应高度
           best_start_x, best_start_y, height[best_start_x][best_start_y]);

    // 路径重构和输出阶段
    build_path(best_start_x, best_start_y, max_length, 0); // 构造完整的滑行路径

    // 输出滑行路线（按高度值显示）
    printf("滑行路线: ");
    for (int i = 0; i < max_length; i++)
    {                                                 // 遍历路径中的每个位置
        printf("%d", height[path[i][0]][path[i][1]]); // 输出该位置的高度值
        if (i < max_length - 1)
            printf(" -> "); // 在相邻位置间添加箭头分隔符
    }
    printf("\n"); // 路径输出结束后换行

    // 输出坐标路线（按坐标显示）
    printf("坐标路线: ");
    for (int i = 0; i < max_length; i++)
    {                                              // 遍历路径中的每个位置
        printf("(%d,%d)", path[i][0], path[i][1]); // 输出该位置的坐标
        if (i < max_length - 1)
            printf(" -> "); // 在相邻位置间添加箭头分隔符
    }
    printf("\n"); // 坐标输出结束后换行

    return 0; // 程序正常结束，返回0表示成功执行
}
