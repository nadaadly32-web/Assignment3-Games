#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
#include <optional>
#include <utility>
using namespace bgf;

class UltimateBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = ' ';
    static constexpr char DRAW = 'D';

    std::array<std::array<char, 3>, 3> winners{};
    int forcedBoard = -1;

    bool checkSmallBoardWin(int boardRow, int boardCol, char symbol) const;
    bool isSmallBoardFull(int boardRow, int boardCol) const;
    bool isFreeChoice() const;
    bool isLargeBoardWin(char symbol) const;

public:
    UltimateBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>>
        get_valid_moves(char symbol) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    // Getters required for AI
    char get_small_board_status(int boardRow, int boardCol) const;

    char get_small_cell(
        int boardRow, int boardCol,
        int cellRow, int cellCol
    ) const;

    std::optional<std::pair<int, int>> get_forced_board() const;

    bool is_small_board_active(int boardRow, int boardCol) const;
};

class UltimateConsoleUI : public ConsoleUI<char>
{
public:
    UltimateConsoleUI();

    void display_message(const std::string& message) override;

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;

    PlayerType choose_type(const std::string& label);

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;

    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};