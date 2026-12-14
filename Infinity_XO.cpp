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
// ==================== Check Win ====================

bool InfinityBoard::is_win(const Player<char>& player) const {
    char sym = toupper(player.get_symbol());

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == sym &&
            board[i][1] == sym &&
            board[i][2] == sym) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == sym &&
            board[1][j] == sym &&
            board[2][j] == sym) {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] == sym &&
        board[1][1] == sym &&
        board[2][2] == sym) {
        return true;
    }

    // Check secondary diagonal
    if (board[0][2] == sym &&
        board[1][1] == sym &&
        board[2][0] == sym) {
        return true;
    }

    return false;
}

// ==================== Check Draw ====================

bool InfinityBoard::is_draw(const Player<char>& player) const {
    return false;
}

// ==================== Get Valid Moves ====================

vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            // Check if the cell is empty
            if (board[i][j] == BLANK) {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// ==================== InfinityConsoleUI ====================

InfinityConsoleUI::InfinityConsoleUI() : ConsoleUI<char>(3) {}
//=======================setup the two players ===========================
array<shared_ptr<Player<char>>, 2>
InfinityConsoleUI::setup_players() {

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
// ==================================get human move ===============================================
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
