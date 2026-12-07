#pragma once
#include"BoardGame_Framework.h"
using namespace bgf;

class ObstacleBoard : public Board<char> {
    private:
        const int SIZE = 6;
        const char EMPTY = ' ';
        const char OBSTACLE = '#';

        int movesThisRound = 0;

        void addObstacles(int count);
        int countDirection(int row, int col, int dr, int dc, char symbol) const;
        bool checkFourFrom(int row, int col, char symbol) const;
        bool isBoardFull() const;
    public:
        ObstacleBoard(); 
        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override; 
        std::unique_ptr<Board<char>> clone() const override; 
};