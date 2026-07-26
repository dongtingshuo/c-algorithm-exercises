#!/usr/bin/env bash
set -euo pipefail

if [[ "$#" -ne 6 ]]; then
  echo "usage: run_tests.sh QUEENS KNAPSACK HUFFMAN SKIING STICKS SOURCE_DIR" >&2
  exit 2
fi

queens_bin=$1
knapsack_bin=$2
huffman_bin=$3
skiing_bin=$4
sticks_bin=$5
source_dir=$6

"$queens_bin" | grep -F "总共找到 92 个解决方案"

printf '10\n5\n3 5 2 7 1\n' |
  "$knapsack_bin" |
  grep -F "共找到 3 个解"

"$skiing_bin" < "$source_dir/滑雪场/小测试数据.txt" |
  grep -F "最长滑雪路径长度: 9"

printf '5\n4 9\n5 2\n2 1\n3 5\n1 4\n' |
  "$sticks_bin" |
  grep -F "最少准备时间: 2分钟"

huffman_work=$(mktemp -d)
trap 'rm -rf "$huffman_work"' EXIT
cp "$source_dir/哈夫曼/tobetrans.dat" "$huffman_work/tobetrans.dat"
{
  printf 'I\n'
  sed -n '1,29p' "$source_dir/哈夫曼/测试数据.txt"
  printf 'C\nD\nQ\n'
} |
  (
    cd "$huffman_work"
    "$huffman_bin"
  ) >/dev/null
cmp "$huffman_work/tobetrans.dat" "$huffman_work/textfile"

echo "All algorithm smoke tests passed."
