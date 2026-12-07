#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;

class UltimateAIPlayer : public Player<char>{
private:
    const int MAX_DEPTH = 3;
    char opponent_symbol() const;
    int evaluate(const Board<char>& board) const;
    int minimax(Board<char>& board, int depth, bool is_maximizing, int alpha, int beta) const;
    int evaluateLine(int own, int empty, int twoMarks, int oneMark) const;

public:
    UltimateAIPlayer(std::string name, char symbol);
    std::optional<Move<char>> choose_move() override;
};