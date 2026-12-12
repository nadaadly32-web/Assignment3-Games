#include "Infinity_XO.h"
#include <iostream>
#include <limits>
using namespace std;
using namespace bgf;

InfinityUI::InfinityUI() : ConsoleUI<char>(3) {
    
}

optional<Move<char>> InfinityUI::get_human_move(const Player<char>& player) {
    int row, col;
    cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column: ";

    if (!(std::cin >> row >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(row, col, player.get_symbol());
}