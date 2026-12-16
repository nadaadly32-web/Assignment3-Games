#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ==================== FourByFourBoard ====================

class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MOVES = 50;

    int movesWithoutWin = 0;

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>>
        get_valid_moves(char symbol) const override;
};


// ==================== FourByFourAIPlayer ====================

class FourByFourAIPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;   // search depth limit

    char opponent_symbol() const;

    int minimax(bgf::Board<char>& board, bool maximizing, int depth) const;

public:
    FourByFourAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


// ==================== FourByFourConsoleUI ====================

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
private:
    void read_cell(
        const std::string& prompt,
        int& row,
        int& col
    );

    std::shared_ptr<bgf::Player<char>>
        create_player(const std::string& label, char symbol);

public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
