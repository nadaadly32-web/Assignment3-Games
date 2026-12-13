#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <optional>
#include <string>
#include <array>

using namespace bgf;

class FourInRowBoard : public Board<char> {
private:
    static const char BLANK = ' ';

public:
    FourInRowBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::unique_ptr<Board<char>> clone() const override;

    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};


class FourInRowMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol;

    int evaluate_board(FourInRowBoard& board);

    int minimax(FourInRowBoard& board, int depth, bool isMaximizing);

public:
    FourInRowMinimaxPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};


class FourInRowConsoleUI : public ConsoleUI<char> {
public:
    FourInRowConsoleUI();

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;

    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};
