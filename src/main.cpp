#include "game.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

#ifdef _WIN32
#include <conio.h>
#define CLEAR_SCREEN "cls"
#else
#include <termios.h>
#include <unistd.h>
#define CLEAR_SCREEN "clear"
int _getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

void clearScreen() { std::system(CLEAR_SCREEN); }

void printBoard(const Game2048& game) {
    std::cout << "\n  分数: " << game.getScore() << "\n\n";
    std::cout << "  +------+------+------+------+\n";
    for (int r = 0; r < 4; r++) {
        std::cout << "  |";
        for (int c = 0; c < 4; c++) {
            int val = game.getCell(r, c);
            if (val == 0)
                std::cout << "      |";
            else
                std::cout << std::setw(4) << val << "  |";
        }
        std::cout << "\n  +------+------+------+------+\n";
    }
    std::cout << "\n";
}

int main() {
    Game2048 game;

    std::cout << "=== 2048 ===\n";
    std::cout << "WASD / 方向键 移动, R 重来, Q 退出\n\n";

    while (true) {
        clearScreen();
        printBoard(game);

        if (game.hasWon())
            std::cout << "  *** 你达到了 2048！ ***\n";

        if (game.isGameOver()) {
            std::cout << "  *** 游戏结束 ***\n";
            std::cout << "  最终分数: " << game.getScore() << "\n";
            std::cout << "  按任意键退出...\n";
            _getch();
            break;
        }

        int ch = _getch();
        if (ch == 'q' || ch == 'Q') break;

        switch (ch) {
            case 'w': case 'W': case 72: game.moveUp();    break;
            case 's': case 'S': case 80: game.moveDown();  break;
            case 'a': case 'A': case 75: game.moveLeft();  break;
            case 'd': case 'D': case 77: game.moveRight(); break;
            case 'r': case 'R': game.reset();              break;
        }
    }

    std::cout << "\nbye\n";
    return 0;
}
