#include "test_runner.h"
#include "../src/game.h"

// --- 初始状态 ---

TEST(GameTest, NewGameHasTwoTiles) {
    Game2048 g;
    int count = 0;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            if (g.getCell(r, c) != 0) count++;
    EXPECT_EQ(count, 2);
}

TEST(GameTest, NewGameScoreIsZero) {
    Game2048 g;
    EXPECT_EQ(g.getScore(), 0);
}

TEST(GameTest, ResetClearsBoardAndScore) {
    Game2048 g;
    g.setCell(0, 0, 64);
    g.setCell(1, 1, 128);
    g.reset();
    int count = 0;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            if (g.getCell(r, c) != 0) count++;
    EXPECT_EQ(count, 2);
    EXPECT_EQ(g.getScore(), 0);
}

// --- 左移 ---

TEST(MoveLeftTest, SlideSingleTile) {
    Game2048 g;
    const int b[4][4] = {{0,0,0,2},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getCell(0, 0), 2);
}

TEST(MoveLeftTest, SlideTwoTilesNoMerge) {
    Game2048 g;
    const int b[4][4] = {{0,2,0,4},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getCell(0, 0), 2);
    EXPECT_EQ(g.getCell(0, 1), 4);
}

TEST(MoveLeftTest, MergeAdjacent) {
    Game2048 g;
    const int b[4][4] = {{2,2,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getCell(0, 0), 4);
}

TEST(MoveLeftTest, MergeIncreasesScore) {
    Game2048 g;
    const int b[4][4] = {{2,2,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getScore(), 4);
}

TEST(MoveLeftTest, DoubleMergeSeparatePairs) {
    Game2048 g;
    const int b[4][4] = {{2,2,2,2},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getCell(0, 0), 4);
    EXPECT_EQ(g.getCell(0, 1), 4);
    EXPECT_EQ(g.getScore(), 8);
}

TEST(MoveLeftTest, NoCascadingMerge) {
    Game2048 g;
    const int b[4][4] = {{2,2,4,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getCell(0, 0), 4);
    EXPECT_EQ(g.getCell(0, 1), 4);
}

// --- 右移 ---

TEST(MoveRightTest, SlideToRight) {
    Game2048 g;
    const int b[4][4] = {{2,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveRight();
    EXPECT_EQ(g.getCell(0, 3), 2);
}

TEST(MoveRightTest, MergeToRight) {
    Game2048 g;
    const int b[4][4] = {{2,0,0,2},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveRight();
    EXPECT_EQ(g.getCell(0, 3), 4);
    EXPECT_EQ(g.getScore(), 4);
}

// --- 上移 ---

TEST(MoveUpTest, SlideUp) {
    Game2048 g;
    const int b[4][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,2,0,0}};
    g.setBoard(b);
    g.moveUp();
    EXPECT_EQ(g.getCell(0, 1), 2);
}

TEST(MoveUpTest, MergeUp) {
    Game2048 g;
    const int b[4][4] = {{0,2,0,0},{0,2,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveUp();
    EXPECT_EQ(g.getCell(0, 1), 4);
    EXPECT_EQ(g.getScore(), 4);
}

// --- 下移 ---

TEST(MoveDownTest, SlideDown) {
    Game2048 g;
    const int b[4][4] = {{0,2,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveDown();
    EXPECT_EQ(g.getCell(3, 1), 2);
}

TEST(MoveDownTest, MergeDown) {
    Game2048 g;
    const int b[4][4] = {{0,4,0,0},{0,4,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveDown();
    EXPECT_EQ(g.getCell(3, 1), 8);
    EXPECT_EQ(g.getScore(), 8);
}

// --- 分数累加 ---

TEST(ScoreTest, AccumulatesAcrossMoves) {
    Game2048 g;
    const int b[4][4] = {{2,2,0,0},{2,2,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    g.moveLeft();
    EXPECT_EQ(g.getScore(), 8);
    g.moveUp();
    EXPECT_GE(g.getScore(), 16);
}

// --- 游戏结束 ---

TEST(GameOverTest, NotGameOverWithEmptyCells) {
    Game2048 g;
    const int b[4][4] = {{2,4,8,16},{32,64,128,256},{512,1024,0,0},{0,0,0,0}};
    g.setBoard(b);
    EXPECT_FALSE(g.isGameOver());
}

TEST(GameOverTest, GameOverWhenFullAndNoMerges) {
    Game2048 g;
    const int b[4][4] = {{2,4,8,16},{32,64,128,256},{2,4,8,16},{32,64,128,256}};
    g.setBoard(b);
    EXPECT_TRUE(g.isGameOver());
}

// --- 胜利判定 ---

TEST(WinTest, HasWonWith2048) {
    Game2048 g;
    const int b[4][4] = {{0,0,0,0},{0,2048,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    EXPECT_TRUE(g.hasWon());
}

TEST(WinTest, NotWonWithout2048) {
    Game2048 g;
    const int b[4][4] = {{0,0,0,0},{0,1024,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    EXPECT_FALSE(g.hasWon());
}

// --- 边界 ---

TEST(EdgeCaseTest, EmptyBoardMoveDoesNotCrash) {
    Game2048 g;
    const int b[4][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    g.setBoard(b);
    EXPECT_NO_THROW(g.moveLeft());
    EXPECT_NO_THROW(g.moveRight());
    EXPECT_NO_THROW(g.moveUp());
    EXPECT_NO_THROW(g.moveDown());
}

int main() {
    return run_all_tests();
}
