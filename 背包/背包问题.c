#include <stdio.h>

#define MAX_ITEMS 20   // 定义常量：最大物品数量为20个

// 全局变量定义
int items[MAX_ITEMS];  // 物品体积数组，存储每个物品的体积
int n;                 // 物品总数量
int capacity;          // 背包的目标容量
int count = 0;         // 解的计数器，记录找到多少个有效解

/**
 * 回溯法核心函数 - 递归搜索所有可能的物品组合
 * @param start: 开始考虑的物品索引，用于避免重复选择
 * @param weight: 当前已选物品的总重量
 * @param solution: 当前解数组，存储已选物品的体积
 * @param size: 当前解中物品的个数
 */
void backtrack(int start, int weight, int solution[], int size)
{
    // 基本情况1：找到一个有效解
    if (weight == capacity)          // 如果当前重量正好等于背包容量
    {
        count++;                     // 解的计数器加1
        printf("解%d: (", count);    // 输出解的编号
        for (int i = 0; i < size; i++) // 遍历当前解中的所有物品
        {
            printf("%d", solution[i]); // 输出第i个物品的体积
            if (i < size - 1)         // 如果不是最后一个物品
                printf(", ");         // 输出逗号和空格作为分隔符
        }
        printf(")\n");               // 输出右括号和换行
        return;                      // 找到解后返回，继续寻找其他解
    }

    // 基本情况2：剪枝优化
    if (weight > capacity)           // 如果当前重量已经超过背包容量
        return;                      // 直接返回，不再继续搜索（剪枝）

    // 递归情况：尝试选择每个可能的物品
    for (int i = start; i < n; i++)  // 从start开始遍历所有物品
    {
        if (items[i] > capacity - weight)
            continue;
        solution[size] = items[i];   // 选择第i个物品，将其放入当前解中
        // 递归调用：继续搜索下一层
        // i+1确保不会重复选择，weight+items[i]更新总重量，size+1表示解中多了一个物品
        backtrack(i + 1, weight + items[i], solution, size + 1);
    }
}

/**
 * 主求解函数 - 初始化并开始求解背包问题
 */
void solve(void)
{
    printf("背包容量: %d\n", capacity);    // 输出背包的目标容量
    printf("物品体积: ");                   // 输出提示信息
    for (int i = 0; i < n; i++)             // 遍历所有物品
        printf("%d ", items[i]);            // 输出每个物品的体积，用空格分隔
    printf("\n\n");                        // 输出两个换行，用于格式美观

    count = 0;                              // 重置解的计数器为0
    int solution[MAX_ITEMS];                // 创建解数组，用于存储当前正在构建的解

    printf("开始搜索...\n");                // 输出搜索开始提示
    backtrack(0, 0, solution, 0);          // 调用回溯函数开始搜索
                                           // 参数：从第0个物品开始，当前重量0，空解，解大小0

    printf("\n共找到 %d 个解\n", count);    // 输出找到的解的总数
    if (count == 0)                         // 如果没有找到任何解
        printf("无解！\n");                 // 输出无解提示
}

/**
 * 主函数 - 程序入口点
 */
int main(void)
{
    // 输出程序标题和算法名称
    printf("=== 背包问题求解程序 ===\n");
    
    // 交互式输入背包容量
    printf("请输入背包容量: ");             // 提示用户输入
    if (scanf("%d", &capacity) != 1 || capacity <= 0)
    {
        fprintf(stderr, "错误：背包容量必须是正整数。\n");
        return 1;
    }

    // 交互式输入物品数量
    printf("请输入物品数量: ");             // 提示用户输入
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_ITEMS)
    {
        fprintf(stderr, "错误：物品数量必须在 1 到 %d 之间。\n", MAX_ITEMS);
        return 1;
    }

    // 交互式输入各物品的体积
    printf("请输入各物品体积: ");           // 提示用户输入
    for (int i = 0; i < n; i++)             // 循环读取n个物品的体积
    {
        if (scanf("%d", &items[i]) != 1 || items[i] <= 0)
        {
            fprintf(stderr, "错误：每件物品的体积必须是正整数。\n");
            return 1;
        }
    }

    printf("\n");                           // 输出一个空行，用于格式美观

    // 调用求解函数开始解决背包问题
    solve();                                // 执行核心求解逻辑

    return 0;                               // 程序正常结束，返回0
}
