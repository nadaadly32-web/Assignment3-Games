#pragma once
#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>
using namespace std;
using namespace bgf;

// ==================== WordBoard ====================

class WordBoard : public Board<char>{
private:
    static constexpr char BLANK = ' ';
    // A container to hold unique words from the dictionary file
    //Searching in an unordered_set takes O(1) average time
    static unordered_set<string> dictionary;
    static unordered_set<string> patterns;
    bool is_word(char a, char b, char c) const;
    bool can_form_word(char a, char b, char c) const;

public:
    WordBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    int count_possible_words(int empty_cells) const;

    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== WordConsoleUI ====================

class WordConsoleUI : public ConsoleUI<char>{
public:
    WordConsoleUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

// ==================== WordMinimaxPlayer ====================

class WordMinimaxPlayer : public Player<char>{
private:
    char opponent_symbol() const;
    int evaluate_board(const WordBoard& board, bool maximizing_turn) const;
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
    WordMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};