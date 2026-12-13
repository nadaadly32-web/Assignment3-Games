#include "Infinity_XO.h"
#include <iostream>
#include <limits>
#include<cctype>
#include <algorithm>

using namespace std;
using namespace bgf;

// ==================== InfinityBoard ====================

InfinityBoard::InfinityBoard() : Board<char>(3, 3, BLANK) {}

bool InfinityBoard::update_board(const Move<char>& move){
    int x = move.get_x();   // row
    int y = move.get_y();   // column
    char sym = toupper(move.get_symbol());
    // Reject moves outside the board or on a taken cell
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    // Place the new mark and remember its position
    board[x][y] = sym;
    history.push_back({x, y});
    n_moves++;

    // From the 7th move on, the oldest mark disappears
    if (history.size() > MAX_MARKS){
        pair<int, int> oldest = history.front();
        history.pop_front();
        board[oldest.first][oldest.second] = BLANK;
    }
    return true;
}

// ==================== InfinityUI ====================

InfinityUI::InfinityUI() : ConsoleUI<char>(3) {}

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
