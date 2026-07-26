/**
 * 课程设计：木棒加工问题 - C语言实现
 * 算法：贪心算法
 * 
 * 问题描述：给定n根木棒的长度和重量，找到加工所有木棒的最少准备时间和加工顺序
 * 准备时间规则：
 * 1. 第一根木棒需要1分钟准备时间
 * 2. 如果当前木棒长度和重量都不小于前一根，则无需准备时间
 * 3. 否则需要1分钟准备时间
 */

#include <stdio.h> 
#include <stdlib.h>   
#include <stdbool.h>  

#define MAX_STICKS 5000 // 定义常量：最大木棒数量为5000根

// 木棒结构体定义 - 存储每根木棒的完整信息
typedef struct
{
    int length;  // 木棒的长度
    int weight;  // 木棒的重量
    int index;   // 木棒的原始索引编号（从0开始）
    bool used;   // 标记木棒是否已被使用过
} Stick;

// 全局变量定义
Stick sticks[MAX_STICKS];   // 木棒数组，存储所有木棒的信息
int n;                      // 木棒的总数量
int best_order[MAX_STICKS]; // 最佳加工顺序数组，存储木棒的原始索引
int processing_group[MAX_STICKS]; // 每根木棒所属的加工组

/**
 * 比较函数 - 用于qsort排序
 * 排序规则：按长度升序排列，长度相同时按重量升序排列
 * @param a: 指向第一个木棒的void指针
 * @param b: 指向第二个木棒的void指针
 * @return: 负数表示a<b，0表示a=b，正数表示a>b
 */
int compare(const void *a, const void *b)
{
    const Stick *sa = (const Stick *)a;
    const Stick *sb = (const Stick *)b;
    if (sa->length != sb->length)  // 如果两根木棒长度不同
    {
        return sa->length < sb->length ? -1 : 1;
    }
    if (sa->weight == sb->weight)
        return 0;
    return sa->weight < sb->weight ? -1 : 1;
}

/**
 * 贪心算法求解函数 - 核心算法实现
 * 思路：将木棒分成若干组，每组内木棒按长度和重量递增排列
 * 每组只需要1分钟准备时间，目标是最小化组数
 * @return: 返回最少需要的准备时间（分钟）
 */
int solve(void)
{
    // 第一步：对所有木棒进行排序，便于后续贪心选择
    qsort(sticks, (size_t)n, sizeof(Stick), compare);

    int time = 0;        // 记录总的准备时间（即组数）
    int order_count = 0; // 记录已经加工的木棒数量

    // 贪心算法主循环：每次找到一个最长的递增序列
    while (order_count < n)  // 当还有未加工的木棒时继续
    {
        time++;              // 开始新的一组，准备时间增加1分钟

        int last_length = 0; // 当前组中上一根木棒的长度
        int last_weight = 0; // 当前组中上一根木棒的重量

        // 贪心选择：遍历所有木棒，找到可以加入当前组的木棒
        for (int i = 0; i < n; i++)
        {
            // 检查木棒是否满足加入当前组的条件：
            // 1. 未被使用过
            // 2. 长度不小于组内上一根木棒
            // 3. 重量不小于组内上一根木棒
            if (!sticks[i].used &&                    // 木棒尚未被使用
                sticks[i].length >= last_length &&    // 长度满足递增要求
                sticks[i].weight >= last_weight)      // 重量满足递增要求
            {
                sticks[i].used = true;                // 标记木棒为已使用
                best_order[order_count] = sticks[i].index; // 记录加工顺序
                processing_group[order_count] = time;
                order_count++;
                last_length = sticks[i].length;      // 更新组内最后一根木棒的长度
                last_weight = sticks[i].weight;      // 更新组内最后一根木棒的重量
            }
        }
    }

    return time;  // 返回最少准备时间
}

/**
 * 主函数 - 程序入口点
 */
int main(void)
{
    // 输出程序标题和算法信息
    printf("=== 木棒加工问题求解 ===\n");

    // 第一步：输入木棒数量
    printf("请输入木棒数量: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_STICKS)
    {
        fprintf(stderr, "错误：木棒数量必须在 1 到 %d 之间。\n", MAX_STICKS);
        return 1;
    }

    // 第二步：逐个输入每根木棒的长度和重量
    printf("请输入每根木棒的长度和重量:\n");
    for (int i = 0; i < n; i++)         // 循环读取n根木棒的信息
    {
        printf("木棒%d: ", i + 1);       // 提示用户输入第i+1根木棒
        if (scanf("%d %d", &sticks[i].length, &sticks[i].weight) != 2 ||
            sticks[i].length <= 0 || sticks[i].weight <= 0)
        {
            fprintf(stderr, "错误：长度和重量必须是正整数。\n");
            return 1;
        }
        sticks[i].index = i;            // 记录木棒的原始索引编号
        sticks[i].used = false;         // 初始化为未使用状态
    }

    // 第三步：调用求解函数计算最少准备时间
    int min_time = solve();             // 执行贪心算法求解

    // 第四步：输出求解结果
    printf("\n=== 结果 ===\n");
    printf("最少准备时间: %d分钟\n", min_time);  // 输出最少准备时间
    printf("加工分组:\n");

    int current_group = 0;
    for (int i = 0; i < n; i++)
    {
        if (processing_group[i] != current_group)
        {
            current_group = processing_group[i];
            printf("组%d: ", current_group);
        }
        for (int j = 0; j < n; j++)     // 在原木棒数组中查找对应的木棒
        {
            if (sticks[j].index == best_order[i])  // 找到索引匹配的木棒
            {
                printf("(%d,%d)", sticks[j].length, sticks[j].weight); // 输出长度和重量
                if (i + 1 < n && processing_group[i + 1] == current_group)
                    printf(" ");
                else
                    printf("\n");
                break;                  // 找到后跳出内层循环
            }
        }
    }

    return 0;                           // 程序正常结束，返回0
}
