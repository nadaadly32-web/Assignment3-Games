#pragma once
#include"BoardGame_Framework.h"
using namespace bgf;

class ObstacleBoard : public Board<char> {
    private:
        const int SIZE = 6;
        const char EMPTY = ' ';
        const char OBSTACLE = '#';

        int movesThisRound = 0;

        int countDirection(int row, int col, int dr, int dc, char symbol) const;
        bool checkFourFrom(int row, int col, char symbol) const;
        bool isBoardFull() const;
    public:
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
};