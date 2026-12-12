#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <optional>
#include <string>
#include <array>

using namespace bgf;

class SUSBoard : public Board<char> {
private:
    static const char BLANK = ' ';

    int scoreS;
    int scoreU;

    int countSUSAt(int x, int y) const; 

public:
    SUSBoard();

    int get_score(char symbol) const;

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override; 

    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::unique_ptr<Board<char>> clone() const override; 

    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

class SUSMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol;

    int minimax(SUSBoard& board, bool isMaximizing);

public:
    SUSMinimaxPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};

class SUSConsoleUI : public ConsoleUI<char>{
    public:
        SUSConsoleUI();

        std::array<std::shared_ptr<Player<char>>, 2>setup_players() override;

        std::optional<Move<char>>get_human_move(const Player<char>& player) override;
};