#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
#include <optional>
#include <utility>
using namespace bgf;

class InfinityUI : public ConsoleUI<char>{
    public:
        InfinityUI();
        std::optional<Move<char>> 
        get_human_move(const Player<char>& player) override;
};