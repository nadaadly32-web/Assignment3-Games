#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;

// MisereBoard
class MisereBoard : public Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    MisereBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

// MisereMinimaxPlayer
class MisereMinimaxPlayer : public Player<char>
{
private:
    char opponent_symbol() const;

    int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

// MisereConsoleUI
class MisereConsoleUI : public ConsoleUI<char>
{
public:
    MisereConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(
        const Player<char>& player
    ) override;
};
