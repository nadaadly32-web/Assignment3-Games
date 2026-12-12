#include "Misere.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;


// ==================== MisereBoard ====================

MisereBoard::MisereBoard()
    : Board<char>(3, 3, BLANK) {
}


bool MisereBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    return true;
}


bool MisereBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}


bool MisereBoard::is_win(const Player<char>& player) const {
    return false;
}


bool MisereBoard::is_lose(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}


bool MisereBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9;
}


unique_ptr<Board<char>> MisereBoard::clone() const {
    return make_unique<MisereBoard>(*this);
}


vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}


// ==================== MisereMinimaxPlayer ====================

MisereMinimaxPlayer::MisereMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI) {
}


char MisereMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}


int MisereMinimaxPlayer::minimax(
    Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    Player<char> self_probe(
        this->name, this->symbol, PlayerType::AI
    );

    Player<char> opp_probe(
        "Opponent", opponent_symbol(), PlayerType::HUMAN
    );

    if (sim_board.is_lose(self_probe)) return depth - 10;

    if (sim_board.is_lose(opp_probe)) return 10 - depth;

    if (sim_board.is_draw(self_probe)) return 0;


    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);

            best_score = max(
                best_score,
                minimax(sim_board, depth + 1, false)
            );

            sim_board.undo_move(move);
        }

        return best_score;
    }

    else {
        int best_score = numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);

            best_score = min(
                best_score,
                minimax(sim_board, depth + 1, true)
            );

            sim_board.undo_move(move);
        }

        return best_score;
    }
}


optional<Move<char>> MisereMinimaxPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();

    if (!board) return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();

    if (!sim_board) return nullopt;

    vector<Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();

    optional<Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI()
    : ConsoleUI<char>(3) {
}


array<shared_ptr<Player<char>>, 2>
MisereConsoleUI::setup_players() {

    auto create_player = [this](
        const string& label,
        char symbol
    ) -> shared_ptr<Player<char>> {

        string name = prompt_player_name(label);

        PlayerType type = prompt_player_type(label);

        switch (type) {

        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);

        case PlayerType::AI:
            return make_shared<MisereMinimaxPlayer>(name, symbol);

        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


optional<Move<char>>
MisereConsoleUI::get_human_move(const Player<char>& player) {

    int x, y;

    cout << "\n" << player.get_name() << " ("
         << player.get_symbol()
         << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) ||
           x < 0 || x > 2 || y < 0 || y > 2) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return Move<char>(x, y, player.get_symbol());
}