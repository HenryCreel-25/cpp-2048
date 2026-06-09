# 2048 命令行小游戏

C++17 实现的命令行 2048 游戏，含 21 个单元测试。

## 环境要求

- CMake >= 3.14
- 支持 C++17 的编译器（VS 2019+ / GCC 8+ / Clang 7+）

## 编译

在 **Developer Command Prompt for VS** 中：

```bash
cmake -B build -G "Visual Studio 17 2022" -T host=x64 -A x64
cmake --build build --config Debug
```

Linux / macOS：

```bash
cmake -B build
cmake --build build
```

## 运行

```bash
build\Debug\game2048.exe   # Windows
./build/game2048           # Linux / macOS
```

| 按键 | 功能 |
|------|------|
| WASD / ←↑→↓ | 移动 |
| R | 重新开始 |
| Q | 退出 |

## 测试

```bash
build\Debug\test_game.exe
```

## 测试用例（21 个，全部通过）

| 测试 | 内容 |
|------|------|
| NewGameHasTwoTiles | 新游戏有恰好 2 个方块 |
| NewGameScoreIsZero | 初始分数为 0 |
| ResetClearsBoardAndScore | reset() 恢复初始状态 |
| SlideSingleTile | 方块滑到最左侧 |
| SlideTwoTilesNoMerge | 不同数字相邻不合并 |
| MergeAdjacent | 两个 2 合并为 4 |
| MergeIncreasesScore | 合并且分数增加 |
| DoubleMergeSeparatePairs | [2,2,2,2] -> [4,4,0,0]，分数 +8 |
| NoCascadingMerge | [2,2,4,0] -> [4,4,0,0]，不级联 |
| SlideToRight | 方块滑到最右侧 |
| MergeToRight | 右侧合并 |
| SlideUp | 方块滑到顶部 |
| MergeUp | 上方合并 |
| SlideDown | 方块滑到底部 |
| MergeDown | 下方合并 |
| AccumulatesAcrossMoves | 分数跨回合累加 |
| NotGameOverWithEmptyCells | 有空位 = 未结束 |
| GameOverWhenFullAndNoMerges | 满棋盘无合并 = 结束 |
| HasWonWith2048 | 出现 2048 = 获胜 |
| NotWonWithout2048 | 最大 1024 = 未获胜 |
| EmptyBoardMoveDoesNotCrash | 空棋盘四方向移动不崩溃 |

## 结构

```
cpp-2048/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── game.h
│   ├── game.cpp      # 棋盘、移动、合并、计分、胜负
│   └── main.cpp      # 命令行界面
└── tests/
    ├── test_runner.h # 测试框架（自包含，无外部依赖）
    └── test_game.cpp # 21 个测试用例
```

## 实现说明

- 所有移动最终调用 `slideLeft()`：右 = 翻转行 → 左移 → 翻转回；上/下 = 转置 + 翻转 + 左移
- 合并非级联：`[2,2,4,0]` 左移得 `[4,4,0,0]`，不是 `[8,0,0,0]`
- 测试框架 `test_runner.h` 用宏 + 全局对象自动注册，不需要 Google Test 或网络
