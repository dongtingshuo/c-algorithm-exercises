# Contributing / 贡献指南

Contributions that improve correctness, portability, tests, or explanations are
welcome. / 欢迎改进正确性、可移植性、测试或题解说明。

1. Keep each change focused on one exercise. / 每次改动聚焦一道题。
2. Preserve standard C11 compatibility and Unicode path handling. / 保持 C11
   兼容，并注意中文路径。
3. Add or update deterministic fixtures for behavior changes. / 行为变化需同步
   更新确定性测试数据。
4. Run the full sanitizer-backed suite before submitting. / 提交前运行完整的
   sanitizer 测试：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DALGORITHMS_ENABLE_SANITIZERS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```
