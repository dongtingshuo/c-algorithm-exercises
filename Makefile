CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wformat=2 -std=c11
BUILD_DIR := build

TARGETS := \
	$(BUILD_DIR)/eight_queens \
	$(BUILD_DIR)/knapsack \
	$(BUILD_DIR)/huffman \
	$(BUILD_DIR)/skiing \
	$(BUILD_DIR)/wooden_sticks

.PHONY: all test clean

all: $(TARGETS)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/eight_queens: 八皇后/八皇后问题.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/knapsack: 背包/背包问题.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/huffman: 哈夫曼/哈夫曼编码.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/skiing: 滑雪场/滑雪场问题.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/wooden_sticks: 木棒加工/木棒加工问题.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $<

test: all
	bash tests/run_tests.sh \
		"$(CURDIR)/$(BUILD_DIR)/eight_queens" \
		"$(CURDIR)/$(BUILD_DIR)/knapsack" \
		"$(CURDIR)/$(BUILD_DIR)/huffman" \
		"$(CURDIR)/$(BUILD_DIR)/skiing" \
		"$(CURDIR)/$(BUILD_DIR)/wooden_sticks" \
		"$(CURDIR)"

clean:
	rm -rf "$(BUILD_DIR)"
