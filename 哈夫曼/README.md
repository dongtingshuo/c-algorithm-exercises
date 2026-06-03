# Huffman Coding System Guide / 哈夫曼编码系统使用说明

English | 中文

## Build / 编译程序

```bash
gcc -o 哈夫曼编码 哈夫曼编码.c
```

## Run / 运行程序

```bash
./哈夫曼编码
```

## Commands / 功能说明

- **I**: Initialize. Read characters and weights from the terminal and build the Huffman tree. / 初始化：从终端读入字符集和权值，建立哈夫曼树。
- **C**: Encode `tobetrans.dat` and save the result to `codefile`. / 编码：对 `tobetrans.dat` 文件进行编码，结果保存到 `codefile`。
- **D**: Decode `codefile` and save the result to `textfile`. / 解码：对 `codefile` 进行解码，结果保存到 `textfile`。
- **P**: Print code. Display `codefile` with 50 characters per line. / 打印代码：显示 `codefile` 内容，每行 50 个字符。
- **T**: Print tree structure. / 打印树：显示哈夫曼树结构。
- **Q**: Quit. / 退出程序。

## Test Data / 测试数据

- `tobetrans.dat`: text file to encode / 待编码的文本文件
- `简单测试.txt`: simple test data with 4 characters / 4 个字符的简单测试数据
- `测试数据.txt`: full test data with 27 characters / 27 个字符的完整测试数据

## Generated Files / 生成文件

- `huffman`: binary file storing the Huffman tree / 保存哈夫曼树的二进制文件
- `codefile`: encoded result / 编码结果
- `codeprint`: formatted encoded result / 格式化后的编码结果
- `textfile`: decoded result / 解码结果
- `treeprint`: printed tree structure / 树结构打印结果

## Example Workflow / 使用示例

1. Run the program and choose `I` to initialize. / 运行程序后选择 `I` 进行初始化。
2. Enter the character count and character-weight pairs. / 输入字符个数和字符权值对。
3. Choose `C` to encode. / 选择 `C` 进行编码。
4. Choose `D` to decode and verify. / 选择 `D` 进行解码验证。
5. Choose `P` to view the encoded result. / 选择 `P` 查看编码结果。
6. Choose `T` to view the Huffman tree structure. / 选择 `T` 查看哈夫曼树结构。
