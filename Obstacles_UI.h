#ifndef OBSTACLES_UI_H
#define OBSTACLES_UI_H

#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std;

class ObstaclesUI : public bgf::ConsoleUI<char>
{
public:
    ObstaclesUI();

    PlayerType choose_type(const string& label);

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif