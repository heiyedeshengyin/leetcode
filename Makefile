SHELL := /bin/bash
JOBS ?= 8
ID ?= 1
N ?= 100
IDS ?=

.PHONY: help list show run bench compile build test compdb vscode stats clean doctor

help:
	@echo "LeetCode 前 500 题 C++ 刷题工程"
	@echo ""
	@echo "  make list                 列出题目"
	@echo "  make show ID=1            查看题目信息（./lc show 1 --statement 可看题面）"
	@echo "  make run ID=1             编译并运行样例"
	@echo "  make bench ID=1 N=1000    多次运行，分析用时与内存"
	@echo "  make compile ID=1         只编译单题"
	@echo "  make build JOBS=8         并行编译全部 C++ 模板"
	@echo "  make test IDS=\"1 2 3\"     批量运行（默认全部，未完成的模板会失败）"
	@echo "  make compdb               生成 clangd 使用的 compile_commands.json"
	@echo "  make vscode               生成 VS Code 的 launch.json 与 tasks.json"
	@echo "  make clean                清理 build/ 产物"
	@echo ""
	@echo "更完整的命令请直接运行 ./lc --help。"

list:
	@./lc list

show:
	@./lc show $(ID) --statement

run:
	@./lc run $(ID)

bench:
	@./lc bench $(ID) -n $(N)

compile:
	@./lc compile $(ID) --force

build:
	@./lc build --all -j $(JOBS) --quiet

test:
	@if [ -z "$(IDS)" ]; then ./lc test --all -j $(JOBS); else ./lc test $(IDS) -j $(JOBS) --verbose; fi

compdb:
	@./lc compdb

vscode:
	@./lc vscode

stats:
	@./lc stats

clean:
	@./lc clean

doctor:
	@./lc doctor
