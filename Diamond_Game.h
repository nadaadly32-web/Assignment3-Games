
#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;


// ==================== DiamondBoard ====================

class DiamondBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    DiamondBoard();

    bool update_board(const Move<char>& move) override;

    bool undo_move(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;

    vector<Move<char>> get_valid_moves(char symbol) const;

    bool is_valid_cell(int x, int y) const;
};


// ==================== DiamondMinimaxPlayer ====================

class DiamondMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;

    int minimax(
        Board<char>& sim_board,
        int depth,
        bool is_maximizing
    ) const;

public:
    DiamondMinimaxPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};


// ==================== DiamondConsoleUI ====================

class DiamondConsoleUI : public ConsoleUI<char> {
public:
    DiamondConsoleUI();

    void display_board_matrix(
        const vector<vector<char>>& matrix
    ) const override;

    array<shared_ptr<Player<char>>, 2>
        setup_players() override;

    optional<Move<char>>
        get_human_move(const Player<char>& player) override;
};
