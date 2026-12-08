#pragma once
#include "BoardGame_Framework.h"
#include "UltimateBoard.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

using namespace std;
using namespace bgf;

class UltimateConsoleUI : public ConsoleUI<char>
{
public:
    UltimateConsoleUI();

    void display_message(const string& message) override;

    void display_board_matrix(const vector<vector<char>>& matrix) const override;

    PlayerType choose_type(const std::string& label);

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(const Player<char>& player) override;
};