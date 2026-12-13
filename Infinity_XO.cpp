#include "Infinity_XO.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;


// ==================== Constructor ====================

InfinityUI::InfinityUI() : ConsoleUI<char>(3) {

}

// ==================== Setup Players ====================

array<shared_ptr<Player<char>>, 2>
InfinityUI::setup_players() {

    auto create_player = [this](
        const string& label,
        char symbol
    ) -> shared_ptr<Player<char>> {

        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {

        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);

        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(
                name,
                symbol,
                PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


// ==================== Get Human Move ====================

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
