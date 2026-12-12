#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace bgf;
using namespace std;

// ==================== FiveByFiveBoard ====================

class FiveByFiveBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    FiveByFiveBoard();

    bool update_board(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    int count_sequences(char symbol) const;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== FiveByFiveConsoleUI ====================

class FiveByFiveConsoleUI : public ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};



class FiveByFiveAI : public Player<char> {
private:
    int evaluate_board(const FiveByFiveBoard& board) const;
    int minimax(FiveByFiveBoard board, int depth, bool maximizingPlayer, int alpha, int beta) const;

public:
    FiveByFiveAI(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
