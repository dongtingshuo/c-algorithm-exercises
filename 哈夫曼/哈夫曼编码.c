/**
 * 课程设计：哈夫曼编码系统
 * 功能：I-初始化, C-编码, D-解码, P-打印代码, T-打印树
 * 实现哈夫曼编码算法，用于数据压缩和解压缩
 */

#include <stdio.h>     
#include <stdlib.h>    
#include <string.h>    

#define MAXN 100        // 定义最大字符数常量为100，限制可处理的不同字符种类
#define MAXCODE 256     // 定义最大编码长度常量为256，限制单个字符的哈夫曼编码最大位数

// 哈夫曼树节点结构体定义
typedef struct
{
    int weight;         // 节点权重，表示字符出现频率或内部节点的权重和
    int parent;         // 父节点在数组中的索引，0表示无父节点（根节点）
    int lchild;         // 左孩子节点在数组中的索引，0表示无左孩子
    int rchild;         // 右孩子节点在数组中的索引，0表示无右孩子
    char ch;            // 存储的字符，只有叶子节点存储实际字符
} HTNode;

// 全局变量声明
HTNode HT[2 * MAXN];          // 哈夫曼树节点数组，大小为2*MAXN-1（n个叶子节点+n-1个内部节点）
char HuffCode[MAXN][MAXCODE]; // 哈夫曼编码表，存储每个字符对应的二进制编码字符串
int n;                        // 实际字符个数，用户输入的不同字符种类数量

/**
 * 在哈夫曼树构建过程中选择两个权重最小且未被选择的节点
 */
void Select(int m, int *s1, int *s2)
{
    int min1 = 999999, min2 = 999999;  // 初始化最小和第二小权重为极大值
    *s1 = *s2 = 0;                     // 初始化选中节点索引为0

    // 遍历所有候选节点，寻找权重最小的两个未被选择的节点
    for (int i = 1; i <= m; i++)
    {
        if (HT[i].parent == 0)         // 检查节点是否未被选择（parent为0表示未被选择）
        { 
            // 如果当前节点权重小于当前最小权重
            if (HT[i].weight < min1)
            {
                min2 = min1;           // 原最小值变为第二小值
                *s2 = *s1;             // 原最小节点索引变为第二小节点索引
                min1 = HT[i].weight;   // 更新最小权重
                *s1 = i;               // 更新最小节点索引
            }
            // 如果当前节点权重小于第二小权重且不是已选的最小节点
            else if (HT[i].weight < min2 && i != *s1)
            {
                min2 = HT[i].weight;   // 更新第二小权重
                *s2 = i;               // 更新第二小节点索引
            }
        }
    }
}

/**
 * 创建哈夫曼树的主要函数
 * 从用户输入读取字符和权重，构建完整的哈夫曼树
 */
void CreateHuffmanTree()
{
    printf("请输入字符个数: ");       // 提示用户输入字符种类数量
    scanf("%d", &n);                 // 读取字符个数到全局变量n

    // 初始化哈夫曼树数组的所有节点
    for (int i = 1; i <= 2 * n - 1; i++)  // 总共需要2n-1个节点（n个叶子+n-1个内部）
    {
        HT[i].parent = HT[i].lchild = HT[i].rchild = 0;  // 将父节点和子节点索引初始化为0
        HT[i].weight = 0;             // 权重初始化为0
        HT[i].ch = '\0';              // 字符初始化为空字符
    }

    // 从用户输入读取每个字符及其权重
    for (int i = 1; i <= n; i++)     // 只读取前n个位置（叶子节点）
    {
        printf("输入第%d个字符和权重: ", i);  // 提示用户输入格式
        scanf(" %c %d", &HT[i].ch, &HT[i].weight);  // 读取字符和对应权重
    }

    // 构建哈夫曼树的核心算法：自底向上合并节点
    for (int i = n + 1; i <= 2 * n - 1; i++)  // 从第n+1个位置开始创建内部节点
    {
        int s1, s2;                   // 声明用于接收最小权重节点索引的变量
        Select(i - 1, &s1, &s2);     // 在前i-1个节点中选择两个最小权重的未选节点
        HT[s1].parent = HT[s2].parent = i;  // 将选中的两个节点的父节点设为当前节点
        HT[i].lchild = s1;            // 设置当前节点的左孩子
        HT[i].rchild = s2;            // 设置当前节点的右孩子
        HT[i].weight = HT[s1].weight + HT[s2].weight;  // 当前节点权重为两个子节点权重之和
    }
}

/**
 * 生成哈夫曼编码表
 * 对每个叶子节点从根到叶的路径生成对应的二进制编码
 */
void CreateHuffmanCode()
{
    char code[MAXCODE];               // 临时存储单个字符编码的数组

    // 为每个字符生成哈夫曼编码
    for (int i = 1; i <= n; i++)     // 遍历所有叶子节点（字符节点）
    {
        int start = 0;                // 编码字符串的当前位置索引
        int c = i, f = HT[i].parent;  // c为当前节点，f为其父节点

        // 从叶子节点向根节点回溯，生成编码路径
        while (f != 0)                // 当还未到达根节点时
        {
            // 判断当前节点是父节点的左孩子还是右孩子
            if (HT[f].lchild == c)
                code[start++] = '0';  // 左孩子编码为'0'
            else
                code[start++] = '1';  // 右孩子编码为'1'
            c = f;                    // 向上移动到父节点
            f = HT[f].parent;         // 获取新的父节点
        }
        code[start] = '\0';           // 在编码字符串末尾添加结束符

        // 反转编码字符串（因为是从叶子到根生成的，需要颠倒顺序）
        int len = strlen(code);       // 获取编码字符串长度
        for (int j = 0; j < len / 2; j++)  // 只需交换前一半和后一半
        {
            char temp = code[j];                    // 临时存储当前字符
            code[j] = code[len - 1 - j];           // 将对称位置的字符移到当前位置
            code[len - 1 - j] = temp;              // 将原字符放到对称位置
        }
        strcpy(HuffCode[i], code);    // 将生成的编码复制到编码表中
    }
}

/**
 * 将构建好的哈夫曼树保存到文件中
 * 保存节点个数和整个树结构数组
 */
void SaveHuffmanTree()
{
    FILE *fp = fopen("huffman", "wb");  // 以二进制写模式打开文件
    if (!fp)                           // 检查文件是否成功打开
    {
        printf("无法创建huffman文件\n");
        return;                        // 打开失败则返回
    }
    fwrite(&n, sizeof(int), 1, fp);    // 首先写入字符个数
    fwrite(HT, sizeof(HTNode), 2 * n, fp);  // 写入整个哈夫曼树数组（只写前2n个元素）
    fclose(fp);                        // 关闭文件
}

/**
 * 从文件中读取哈夫曼树
 * @return 1表示成功读取，0表示读取失败
 */
int LoadHuffmanTree()
{
    FILE *fp = fopen("huffman", "rb");  // 以二进制读模式打开文件
    if (!fp)                           // 检查文件是否存在并成功打开
    {
        printf("huffman文件不存在,请先初始化\n");
        return 0;                      // 文件不存在，返回失败
    }
    fread(&n, sizeof(int), 1, fp);     // 读取字符个数
    fread(HT, sizeof(HTNode), 2 * n, fp);  // 读取整个哈夫曼树数组
    fclose(fp);                        // 关闭文件
    return 1;                          // 返回成功标志
}

/**
 * I：初始化功能
 * 创建哈夫曼树、生成编码表并保存到文件
 */
void Initialize()
{
    CreateHuffmanTree();               // 创建哈夫曼树
    CreateHuffmanCode();               // 生成哈夫曼编码表
    SaveHuffmanTree();                 // 保存哈夫曼树到文件

    printf("\n字符编码表:\n");         // 输出编码表标题
    for (int i = 1; i <= n; i++)       // 遍历所有字符
    {
        printf("%c: %s\n", HT[i].ch, HuffCode[i]);  // 打印字符及其对应编码
    }
    printf("哈夫曼树已创建并保存到huffman文件\n");
}

/**
 * C：编码功能
 * 读取tobetrans.dat文件中的文本，使用哈夫曼编码进行编码
 */
void Coding()
{
    if (!LoadHuffmanTree())            // 尝试从文件加载哈夫曼树
        return;                        // 加载失败则返回
    CreateHuffmanCode();               // 重新生成编码表

    FILE *fp = fopen("tobetrans.dat", "r");  // 打开待编码文件
    if (!fp)                           // 检查文件是否存在
    {
        printf("tobetrans.dat文件不存在\n");
        return;
    }

    FILE *out = fopen("codefile", "w"); // 创建编码结果输出文件
    char ch;                           // 用于读取单个字符

    // 逐字符读取待编码文件并进行编码
    while ((ch = fgetc(fp)) != EOF)    // 读取字符直到文件结束
    {
        // 在哈夫曼树中查找当前字符
        for (int i = 1; i <= n; i++)   // 遍历所有叶子节点
        {
            if (HT[i].ch == ch)        // 找到匹配的字符
            {
                fprintf(out, "%s", HuffCode[i]);  // 将对应编码写入输出文件
                break;                 // 找到后跳出循环
            }
        }
    }

    fclose(fp);                        // 关闭输入文件
    fclose(out);                       // 关闭输出文件
    printf("编码完成,结果保存在codefile中\n");
}

/**
 * D：解码功能
 * 读取codefile文件中的二进制编码，使用哈夫曼树进行解码
 */
void Decoding()
{
    if (!LoadHuffmanTree())            // 尝试从文件加载哈夫曼树
        return;                        // 加载失败则返回

    FILE *fp = fopen("codefile", "r"); // 打开编码文件
    if (!fp)                           // 检查文件是否存在
    {
        printf("codefile文件不存在\n");
        return;
    }

    FILE *out = fopen("textfile", "w"); // 创建解码结果输出文件
    char ch;                           // 用于读取单个编码位
    int root = 2 * n - 1;              // 哈夫曼树根节点索引（最后一个内部节点）
    int p = root;                      // 当前遍历位置，从根节点开始

    // 逐位读取编码文件并进行解码
    while ((ch = fgetc(fp)) != EOF)    // 读取编码位直到文件结束
    {
        if (ch == '0')                 // 编码位为'0'时
        {
            p = HT[p].lchild;          // 向左子树移动
        }
        else if (ch == '1')            // 编码位为'1'时
        {
            p = HT[p].rchild;          // 向右子树移动
        }

        if (HT[p].lchild == 0)         // 检查是否到达叶子节点（左孩子为0表示叶子）
        { 
            fprintf(out, "%c", HT[p].ch);  // 输出叶子节点对应的字符
            p = root;                  // 重新从根节点开始下一个字符的解码
        }
    }

    fclose(fp);                        // 关闭编码文件
    fclose(out);                       // 关闭解码输出文件
    printf("解码完成,结果保存在textfile中\n");
}

/**
 * P：打印代码文件功能
 * 读取并显示codefile文件内容，每50个字符换行
 */
void PrintCode()
{
    FILE *fp = fopen("codefile", "r"); // 打开编码文件
    if (!fp)                           // 检查文件是否存在
    {
        printf("codefile文件不存在\n");
        return;
    }

    FILE *out = fopen("codeprint", "w"); // 创建格式化输出文件
    char ch;                           // 用于读取单个字符
    int count = 0;                     // 计数器，用于控制换行

    printf("代码文件内容：\n");         // 输出标题
    while ((ch = fgetc(fp)) != EOF)    // 逐字符读取编码文件
    {
        printf("%c", ch);              // 在屏幕上显示字符
        fprintf(out, "%c", ch);        // 同时写入输出文件
        count++;                       // 增加字符计数
        if (count % 50 == 0)           // 每50个字符换行
        {
            printf("\n");              // 屏幕换行
            fprintf(out, "\n");        // 文件换行
        }
    }
    if (count % 50 != 0)               // 如果最后一行不足50个字符
    {
        printf("\n");                  // 补充换行
        fprintf(out, "\n");
    }

    fclose(fp);                        // 关闭输入文件
    fclose(out);                       // 关闭输出文件
    printf("代码已保存到codeprint文件\n");
}

/**
 * 递归打印哈夫曼树结构
 */
void PrintTreeRecursive(FILE *fp, int root, int depth)
{
    if (root == 0)                     // 如果节点索引为0，表示空节点
        return;                        // 直接返回

    // 根据深度打印相应数量的缩进空格
    for (int i = 0; i < depth; i++)    // 循环depth次
    {
        printf("  ");                  // 在屏幕上打印两个空格
        if (fp)                        // 如果文件指针有效
            fprintf(fp, "  ");         // 同时在文件中写入两个空格
    }

    if (HT[root].lchild == 0)          // 检查是否为叶子节点（左孩子为0表示叶子）
    { 
        // 叶子节点：显示字符和权重
        printf("%c(%d)\n", HT[root].ch, HT[root].weight);
        if (fp)                        // 同时写入文件
            fprintf(fp, "%c(%d)\n", HT[root].ch, HT[root].weight);
    }
    else
    { 
        // 内部节点：显示星号和权重
        printf("*(%d)\n", HT[root].weight);
        if (fp)                        // 同时写入文件
            fprintf(fp, "*(%d)\n", HT[root].weight);
        // 递归打印左子树和右子树
        PrintTreeRecursive(fp, HT[root].lchild, depth + 1);  // 打印左子树，深度加1
        PrintTreeRecursive(fp, HT[root].rchild, depth + 1);  // 打印右子树，深度加1
    }
}

/**
 * T：打印哈夫曼树功能
 * 以树形结构显示整个哈夫曼树
 */
void TreePrinting()
{
    if (!LoadHuffmanTree())            // 尝试从文件加载哈夫曼树
        return;                        // 加载失败则返回

    FILE *out = fopen("treeprint", "w"); // 创建树结构输出文件
    printf("哈夫曼树结构：\n");         // 输出标题

    int root = 2 * n - 1;              // 获取根节点索引
    PrintTreeRecursive(out, root, 0);  // 从根节点开始递归打印，初始深度为0

    if (out)                           // 如果文件指针有效
        fclose(out);                   // 关闭输出文件
    printf("树结构已保存到treeprint文件\n");
}

/**
 * 主函数：程序入口点
 * 提供用户交互界面，处理用户选择的各种操作
 */
int main()
{
    char choice;                       // 存储用户选择的操作字符

    // 显示程序标题和操作菜单
    printf("=== 哈夫曼编码系统 ===\n");
    printf("I-初始化  C-编码  D-解码  P-打印代码  T-打印树  Q-退出\n");

    // 主程序循环，持续处理用户输入直到退出
    while (1)                          // 无限循环
    {
        printf("\n请选择操作: ");       // 提示用户输入
        scanf(" %c", &choice);         // 读取用户选择（前面的空格用于跳过前面的换行符）

        // 根据用户选择执行相应操作
        switch (choice)                // 多分支选择结构
        {
        case 'I':                      // 大写I：初始化
        case 'i':                      // 小写i：初始化
            Initialize();              // 调用初始化函数
            break;                     // 跳出switch语句
        case 'C':                      // 大写C：编码
        case 'c':                      // 小写c：编码
            Coding();                  // 调用编码函数
            break;
        case 'D':                      // 大写D：解码
        case 'd':                      // 小写d：解码
            Decoding();                // 调用解码函数
            break;
        case 'P':                      // 大写P：打印代码
        case 'p':                      // 小写p：打印代码
            PrintCode();               // 调用打印代码函数
            break;
        case 'T':                      // 大写T：打印树
        case 't':                      // 小写t：打印树
            TreePrinting();            // 调用打印树函数
            break;
        case 'Q':                      // 大写Q：退出
        case 'q':                      // 小写q：退出
            printf("程序退出\n");       // 显示退出消息
            return 0;                  // 返回0，正常退出程序
        default:                       // 默认情况：无效输入
            printf("无效选择，请重新输入\n");  // 提示错误信息
        }
    }

    return 0;               
}
