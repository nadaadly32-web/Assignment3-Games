#ifndef PYRAMID_GAME_H
#define PYRAMID_GAME_H

#include "BoardGame_Framework.h"

#include <vector>
#include <memory>
#include <string>
#include <array>
#include <optional>

// ==================== Pyramid Board ====================

class PyramidBoard : public bgf::Board<char> {

private:
    static constexpr char BLANK = '.';
    static constexpr char INVALID = '#';

    bool is_valid_cell(int row, int col) const;

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
};


// ==================== Pyramid AI Player ====================

class PyramidAIPlayer : public bgf::Player<char> {

private:
    int minimax(
        bgf::Board<char>& board,
        char aiSymbol,
        char opponentSymbol,
        bool maximizing,
        int depth
    ) const;

public:
    PyramidAIPlayer(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


// ==================== Pyramid UI ====================

class PyramidUI : public bgf::ConsoleUI<char> {

public:
    PyramidUI();

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};

#endif