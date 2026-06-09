#ifndef GAME2048_H
#define GAME2048_H

class Game2048 {
public:
    static constexpr int SIZE = 4;
    static constexpr int WIN_TILE = 2048;

    Game2048();

    bool moveLeft();
    bool moveRight();
    bool moveUp();
    bool moveDown();

    int  getCell(int row, int col) const;
    int  getScore() const;
    bool isGameOver() const;
    bool hasWon() const;

    // 以下方法用于测试时设置棋盘状态
    void setCell(int row, int col, int value);
    void setBoard(const int board[4][4]);
    void setScore(int s) { score_ = s; }
    void addRandomTile();
    void reset();

private:
    int board_[SIZE][SIZE];
    int score_;

    // 向左滑动并合并，不添加随机方块。其他方向通过 transpose / reverseRows 归约
    bool slideLeft();
    void transpose();
    void reverseRows();

    bool hasEmptyCell() const;
    bool canMerge() const;
};

#endif
