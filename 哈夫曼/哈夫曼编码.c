/**
 * 哈夫曼编码系统
 *
 * 该实现面向单字节数据。树文件使用可移植文本格式，并对输入、树文件、
 * 未知字符和截断编码进行校验，避免静默丢失数据。
 */

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 100
#define MAX_CODE_LENGTH MAX_SYMBOLS
#define INPUT_LENGTH 256
#define TREE_MAGIC "HUFFMAN1"

typedef struct
{
    uint64_t weight;
    int parent;
    int left;
    int right;
    unsigned char symbol;
} HuffmanNode;

static HuffmanNode nodes[2 * MAX_SYMBOLS - 1];
static char codes[MAX_SYMBOLS][MAX_CODE_LENGTH + 1];
static int symbol_count = 0;

static void reset_tree(void)
{
    memset(nodes, 0, sizeof(nodes));
    memset(codes, 0, sizeof(codes));
    for (size_t index = 0; index < sizeof(nodes) / sizeof(nodes[0]); ++index)
    {
        nodes[index].parent = -1;
        nodes[index].left = -1;
        nodes[index].right = -1;
    }
    symbol_count = 0;
}

static int read_line(char *buffer, size_t capacity)
{
    if (fgets(buffer, (int)capacity, stdin) == NULL)
    {
        return 0;
    }
    const size_t length = strlen(buffer);
    if (length > 0U && buffer[length - 1U] == '\n')
    {
        buffer[length - 1U] = '\0';
        return 1;
    }
    if (feof(stdin))
    {
        return 1;
    }
    int character = 0;
    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
    return -1;
}

static int parse_positive_int(const char *text, int *value)
{
    char *end = NULL;
    errno = 0;
    const long parsed = strtol(text, &end, 10);
    while (end != NULL && isspace((unsigned char)*end))
    {
        ++end;
    }
    if (errno != 0 || end == text || end == NULL || *end != '\0' || parsed < 1L ||
        parsed > MAX_SYMBOLS)
    {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

static int parse_symbol(const char *token, unsigned char *symbol)
{
    if (strcmp(token, "SPACE") == 0)
    {
        *symbol = (unsigned char)' ';
        return 1;
    }
    if (strcmp(token, "TAB") == 0)
    {
        *symbol = (unsigned char)'\t';
        return 1;
    }
    if (strcmp(token, "NEWLINE") == 0)
    {
        *symbol = (unsigned char)'\n';
        return 1;
    }
    if (token[0] != '\0' && token[1] == '\0')
    {
        *symbol = (unsigned char)token[0];
        return 1;
    }
    if (strlen(token) == 4U && token[0] == '0' && (token[1] == 'x' || token[1] == 'X'))
    {
        char *end = NULL;
        errno = 0;
        const unsigned long parsed = strtoul(token + 2, &end, 16);
        if (errno == 0 && end != token + 2 && *end == '\0' && parsed <= 0xFFUL)
        {
            *symbol = (unsigned char)parsed;
            return 1;
        }
    }
    return 0;
}

static void symbol_name(unsigned char symbol, char *buffer, size_t capacity)
{
    if (symbol == (unsigned char)' ')
    {
        (void)snprintf(buffer, capacity, "SPACE");
    }
    else if (symbol == (unsigned char)'\t')
    {
        (void)snprintf(buffer, capacity, "TAB");
    }
    else if (symbol == (unsigned char)'\n')
    {
        (void)snprintf(buffer, capacity, "NEWLINE");
    }
    else if (isprint(symbol))
    {
        (void)snprintf(buffer, capacity, "%c", symbol);
    }
    else
    {
        (void)snprintf(buffer, capacity, "0x%02X", (unsigned int)symbol);
    }
}

static int select_two(int node_count, int *first, int *second)
{
    *first = -1;
    *second = -1;
    for (int index = 0; index < node_count; ++index)
    {
        if (nodes[index].parent != -1)
        {
            continue;
        }
        if (*first == -1 || nodes[index].weight < nodes[*first].weight ||
            (nodes[index].weight == nodes[*first].weight && index < *first))
        {
            *second = *first;
            *first = index;
        }
        else if (*second == -1 || nodes[index].weight < nodes[*second].weight ||
                 (nodes[index].weight == nodes[*second].weight && index < *second))
        {
            *second = index;
        }
    }
    return *first != -1 && *second != -1;
}

static int build_tree(void)
{
    if (symbol_count == 1)
    {
        return 1;
    }
    for (int index = symbol_count; index < 2 * symbol_count - 1; ++index)
    {
        int first = -1;
        int second = -1;
        if (!select_two(index, &first, &second) ||
            UINT64_MAX - nodes[first].weight < nodes[second].weight)
        {
            return 0;
        }
        nodes[first].parent = index;
        nodes[second].parent = index;
        nodes[index].left = first;
        nodes[index].right = second;
        nodes[index].weight = nodes[first].weight + nodes[second].weight;
    }
    return 1;
}

static int create_codes(void)
{
    if (symbol_count == 1)
    {
        (void)snprintf(codes[0], sizeof(codes[0]), "0");
        return 1;
    }
    for (int index = 0; index < symbol_count; ++index)
    {
        char reversed[MAX_CODE_LENGTH + 1];
        size_t length = 0U;
        int child = index;
        int parent = nodes[child].parent;
        while (parent != -1)
        {
            if (length >= MAX_CODE_LENGTH)
            {
                return 0;
            }
            reversed[length++] = nodes[parent].left == child ? '0' : '1';
            child = parent;
            parent = nodes[child].parent;
        }
        for (size_t offset = 0; offset < length; ++offset)
        {
            codes[index][offset] = reversed[length - offset - 1U];
        }
        codes[index][length] = '\0';
    }
    return 1;
}

static int save_tree(void)
{
    FILE *file = fopen("huffman", "w");
    if (file == NULL)
    {
        perror("huffman");
        return 0;
    }
    int ok = fprintf(file, "%s\n%d\n", TREE_MAGIC, symbol_count) > 0;
    for (int index = 0; ok && index < symbol_count; ++index)
    {
        ok = fprintf(file, "%u %" PRIu64 "\n", (unsigned int)nodes[index].symbol,
                     nodes[index].weight) > 0;
    }
    if (fclose(file) != 0)
    {
        ok = 0;
    }
    if (!ok)
    {
        (void)remove("huffman");
        fprintf(stderr, "写入 huffman 文件失败。\n");
    }
    return ok;
}

static int load_tree(void)
{
    FILE *file = fopen("huffman", "r");
    if (file == NULL)
    {
        fprintf(stderr, "huffman 文件不存在，请先初始化。\n");
        return 0;
    }

    char magic[32];
    int count = 0;
    reset_tree();
    if (fscanf(file, "%31s", magic) != 1 || strcmp(magic, TREE_MAGIC) != 0 ||
        fscanf(file, "%d", &count) != 1 || count < 1 || count > MAX_SYMBOLS)
    {
        fprintf(stderr, "huffman 文件头无效。\n");
        (void)fclose(file);
        return 0;
    }

    for (int index = 0; index < count; ++index)
    {
        unsigned int symbol = 0U;
        uint64_t weight = 0U;
        if (fscanf(file, "%u %" SCNu64, &symbol, &weight) != 2 || symbol > 0xFFU ||
            weight == 0U)
        {
            fprintf(stderr, "huffman 文件中的符号数据无效。\n");
            (void)fclose(file);
            reset_tree();
            return 0;
        }
        for (int previous = 0; previous < index; ++previous)
        {
            if (nodes[previous].symbol == (unsigned char)symbol)
            {
                fprintf(stderr, "huffman 文件包含重复符号。\n");
                (void)fclose(file);
                reset_tree();
                return 0;
            }
        }
        nodes[index].symbol = (unsigned char)symbol;
        nodes[index].weight = weight;
    }
    symbol_count = count;
    (void)fclose(file);
    if (!build_tree() || !create_codes())
    {
        fprintf(stderr, "无法根据 huffman 文件重建编码树。\n");
        reset_tree();
        return 0;
    }
    return 1;
}

static int initialize(void)
{
    char line[INPUT_LENGTH];
    reset_tree();
    printf("请输入字符个数 (1-%d): ", MAX_SYMBOLS);
    if (read_line(line, sizeof(line)) != 1 || !parse_positive_int(line, &symbol_count))
    {
        fprintf(stderr, "字符个数无效。\n");
        reset_tree();
        return 0;
    }

    printf("每行输入“符号 权重”；空格、制表符、换行分别写作 SPACE、TAB、NEWLINE。\n");
    for (int index = 0; index < symbol_count; ++index)
    {
        printf("符号 %d/%d: ", index + 1, symbol_count);
        if (read_line(line, sizeof(line)) != 1)
        {
            fprintf(stderr, "输入提前结束。\n");
            reset_tree();
            return 0;
        }
        char token[32];
        uint64_t weight = 0U;
        char trailing = '\0';
        if (sscanf(line, "%31s %" SCNu64 " %c", token, &weight, &trailing) != 2 ||
            weight == 0U || !parse_symbol(token, &nodes[index].symbol))
        {
            fprintf(stderr, "符号或权重格式无效。\n");
            reset_tree();
            return 0;
        }
        for (int previous = 0; previous < index; ++previous)
        {
            if (nodes[previous].symbol == nodes[index].symbol)
            {
                fprintf(stderr, "符号不能重复。\n");
                reset_tree();
                return 0;
            }
        }
        nodes[index].weight = weight;
    }

    if (!build_tree() || !create_codes() || !save_tree())
    {
        fprintf(stderr, "创建哈夫曼树失败。\n");
        reset_tree();
        return 0;
    }

    printf("\n字符编码表：\n");
    for (int index = 0; index < symbol_count; ++index)
    {
        char name[32];
        symbol_name(nodes[index].symbol, name, sizeof(name));
        printf("%s: %s\n", name, codes[index]);
    }
    printf("哈夫曼树已保存到 huffman。\n");
    return 1;
}

static int find_symbol(unsigned char symbol)
{
    for (int index = 0; index < symbol_count; ++index)
    {
        if (nodes[index].symbol == symbol)
        {
            return index;
        }
    }
    return -1;
}

static int encode_file(void)
{
    if (!load_tree())
    {
        return 0;
    }
    FILE *input = fopen("tobetrans.dat", "rb");
    if (input == NULL)
    {
        fprintf(stderr, "tobetrans.dat 文件不存在。\n");
        return 0;
    }
    FILE *output = fopen("codefile", "wb");
    if (output == NULL)
    {
        perror("codefile");
        (void)fclose(input);
        return 0;
    }

    int ok = 1;
    size_t offset = 0U;
    int character = 0;
    while ((character = fgetc(input)) != EOF)
    {
        const int index = find_symbol((unsigned char)character);
        if (index < 0)
        {
            fprintf(stderr, "偏移 %zu 的字节 0x%02X 不在编码表中；编码已取消。\n", offset,
                    (unsigned int)(unsigned char)character);
            ok = 0;
            break;
        }
        if (fputs(codes[index], output) == EOF)
        {
            fprintf(stderr, "写入 codefile 失败。\n");
            ok = 0;
            break;
        }
        ++offset;
    }
    if (ferror(input))
    {
        fprintf(stderr, "读取 tobetrans.dat 失败。\n");
        ok = 0;
    }
    if (fclose(input) != 0 || fclose(output) != 0)
    {
        ok = 0;
    }
    if (!ok)
    {
        (void)remove("codefile");
        return 0;
    }
    printf("编码完成，结果保存在 codefile。\n");
    return 1;
}

static int decode_file(void)
{
    if (!load_tree())
    {
        return 0;
    }
    FILE *input = fopen("codefile", "rb");
    if (input == NULL)
    {
        fprintf(stderr, "codefile 文件不存在。\n");
        return 0;
    }
    FILE *output = fopen("textfile", "wb");
    if (output == NULL)
    {
        perror("textfile");
        (void)fclose(input);
        return 0;
    }

    const int root = symbol_count == 1 ? 0 : 2 * symbol_count - 2;
    int current = root;
    int ok = 1;
    size_t offset = 0U;
    int bit = 0;
    while ((bit = fgetc(input)) != EOF)
    {
        if (bit != '0' && bit != '1')
        {
            fprintf(stderr, "codefile 在偏移 %zu 包含非二进制字符。\n", offset);
            ok = 0;
            break;
        }
        if (symbol_count == 1)
        {
            if (bit != '0')
            {
                ok = 0;
                break;
            }
            if (fputc(nodes[0].symbol, output) == EOF)
            {
                ok = 0;
                break;
            }
        }
        else
        {
            current = bit == '0' ? nodes[current].left : nodes[current].right;
            if (current < 0 || current >= 2 * symbol_count - 1)
            {
                ok = 0;
                break;
            }
            if (nodes[current].left == -1)
            {
                if (fputc(nodes[current].symbol, output) == EOF)
                {
                    ok = 0;
                    break;
                }
                current = root;
            }
        }
        ++offset;
    }
    if (ferror(input) || (symbol_count > 1 && current != root))
    {
        fprintf(stderr, "codefile 已截断或读取失败。\n");
        ok = 0;
    }
    if (fclose(input) != 0 || fclose(output) != 0)
    {
        ok = 0;
    }
    if (!ok)
    {
        (void)remove("textfile");
        return 0;
    }
    printf("解码完成，结果保存在 textfile。\n");
    return 1;
}

static int print_code(void)
{
    FILE *input = fopen("codefile", "rb");
    FILE *output = fopen("codeprint", "w");
    if (input == NULL || output == NULL)
    {
        fprintf(stderr, "无法打开 codefile 或 codeprint。\n");
        if (input != NULL)
        {
            (void)fclose(input);
        }
        if (output != NULL)
        {
            (void)fclose(output);
        }
        return 0;
    }
    size_t count = 0U;
    int character = 0;
    while ((character = fgetc(input)) != EOF)
    {
        (void)putchar(character);
        (void)fputc(character, output);
        ++count;
        if (count % 50U == 0U)
        {
            (void)putchar('\n');
            (void)fputc('\n', output);
        }
    }
    if (count % 50U != 0U)
    {
        (void)putchar('\n');
        (void)fputc('\n', output);
    }
    const int ok = !ferror(input) && fclose(input) == 0 && fclose(output) == 0;
    return ok;
}

static void print_tree_recursive(FILE *output, int node, int depth)
{
    for (int index = 0; index < depth; ++index)
    {
        printf("  ");
        fprintf(output, "  ");
    }
    if (nodes[node].left == -1)
    {
        char name[32];
        symbol_name(nodes[node].symbol, name, sizeof(name));
        printf("%s (%" PRIu64 ")\n", name, nodes[node].weight);
        fprintf(output, "%s (%" PRIu64 ")\n", name, nodes[node].weight);
        return;
    }
    printf("* (%" PRIu64 ")\n", nodes[node].weight);
    fprintf(output, "* (%" PRIu64 ")\n", nodes[node].weight);
    print_tree_recursive(output, nodes[node].left, depth + 1);
    print_tree_recursive(output, nodes[node].right, depth + 1);
}

static int print_tree(void)
{
    if (!load_tree())
    {
        return 0;
    }
    FILE *output = fopen("treeprint", "w");
    if (output == NULL)
    {
        perror("treeprint");
        return 0;
    }
    const int root = symbol_count == 1 ? 0 : 2 * symbol_count - 2;
    print_tree_recursive(output, root, 0);
    return fclose(output) == 0;
}

int main(void)
{
    char line[INPUT_LENGTH];
    printf("=== 哈夫曼编码系统 ===\n"
           "I-初始化  C-编码  D-解码  P-打印代码  T-打印树  Q-退出\n");
    for (;;)
    {
        printf("\n请选择操作: ");
        const int read_result = read_line(line, sizeof(line));
        if (read_result == 0)
        {
            return 0;
        }
        if (read_result < 0 || line[0] == '\0' || line[1] != '\0')
        {
            fprintf(stderr, "请输入单个命令字母。\n");
            continue;
        }
        switch (toupper((unsigned char)line[0]))
        {
        case 'I':
            (void)initialize();
            break;
        case 'C':
            (void)encode_file();
            break;
        case 'D':
            (void)decode_file();
            break;
        case 'P':
            (void)print_code();
            break;
        case 'T':
            (void)print_tree();
            break;
        case 'Q':
            printf("程序退出。\n");
            return 0;
        default:
            fprintf(stderr, "无效选择，请重新输入。\n");
            break;
        }
    }
}
