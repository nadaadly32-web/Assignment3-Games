
#include "Diamond_Game.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
#include <cstdlib>

using namespace std;


// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : Board<char>(9, 9, BLANK) {
}


bool DiamondBoard::is_valid_cell(int x, int y) const {

    if (x < 0 || x >= 9 || y < 0 || y >= 9) {
        return false;
    }

    if ((x + y) % 2 != 0) {
        return false;
    }

    int r = (x - y + 4) / 2;
    int c = (x + y - 4) / 2;

    return r >= 0 && r < 5 && c >= 0 && c < 5;
}


bool DiamondBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_valid_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    return true;
}


bool DiamondBoard::undo_move(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}


bool DiamondBoard::is_win(const Player<char>& player) const {

    char symbol = player.get_symbol();

    // Directions in the 9x9 diamond representation
    const int dx[] = {0, 1, 1, 2};
    const int dy[] = {2, 1, -1, 0};

    vector<pair<int, vector<pair<int, int>>>> lines;

    for (int length : {3, 4}) {

        for (int x = 0; x < 9; ++x) {
            for (int y = 0; y < 9; ++y) {
                for (int d = 0; d < 4; ++d) {

                    vector<pair<int, int>> cells;
                    bool complete = true;

                    for (int k = 0; k < length; ++k) {

                        int nx = x + k * dx[d];
                        int ny = y + k * dy[d];

                        if (!is_valid_cell(nx, ny) ||
                            board[nx][ny] != symbol) {

                            complete = false;
                            break;
                        }

                        cells.push_back({nx, ny});
                    }

                    if (complete) {
                        lines.push_back({d, cells});
                    }
                }
            }
        }
    }

    for (const auto& line3 : lines) {

        if (line3.second.size() != 3) {
            continue;
        }

        for (const auto& line4 : lines) {

            if (line4.second.size() != 4) {
                continue;
            }

            if (line3.first == line4.first) {
                continue;
            }

            int common = 0;

            for (const auto& cell3 : line3.second) {
                for (const auto& cell4 : line4.second) {

                    if (cell3 == cell4) {
                        ++common;
                    }
                }
            }

            if (common <= 1) {
                return true;
            }
        }
    }

    return false;
}


bool DiamondBoard::is_draw(const Player<char>& player) const {

    if (is_win(player)) {
        return false;
    }

    return n_moves == 25;
}


unique_ptr<Board<char>> DiamondBoard::clone() const {

    return make_unique<DiamondBoard>(*this);
}


vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {

    vector<Move<char>> moves;

    moves.reserve(25 - n_moves);

    for (int x = 0; x < 9; ++x) {
        for (int y = 0; y < 9; ++y) {

            if (is_valid_cell(x, y) && board[x][y] == BLANK) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }

    return moves;
}


// ==================== AI Evaluation ====================

namespace {

bool diamond_cell_valid(int x, int y) {

    if (x < 0 || x >= 9 || y < 0 || y >= 9) {
        return false;
    }

    if ((x + y) % 2 != 0) {
        return false;
    }

    int r = (x - y + 4) / 2;
    int c = (x + y - 4) / 2;

    return r >= 0 && r < 5 && c >= 0 && c < 5;
}


int evaluate_diamond_board(
    const Board<char>& sim_board,
    char ai_symbol,
    char opponent
) {

    const int dx[] = {0, 1, 1, 2};
    const int dy[] = {2, 1, -1, 0};

    const int weights3[] = {0, 1, 6, 30};
    const int weights4[] = {0, 1, 5, 20, 60};

    int score = 0;

    for (int length : {3, 4}) {

        for (int x = 0; x < 9; ++x) {
            for (int y = 0; y < 9; ++y) {
                for (int d = 0; d < 4; ++d) {

                    int ai_count = 0;
                    int opponent_count = 0;
                    bool valid = true;

                    for (int k = 0; k < length; ++k) {

                        int nx = x + k * dx[d];
                        int ny = y + k * dy[d];

                        if (!diamond_cell_valid(nx, ny)) {
                            valid = false;
                            break;
                        }

                        char cell = sim_board.get_cell(nx, ny);

                        if (cell == ai_symbol) {
                            ++ai_count;
                        }
                        else if (cell == opponent) {
                            ++opponent_count;
                        }
                    }

                    if (!valid || (ai_count > 0 && opponent_count > 0)) {
                        continue;
                    }

                    if (ai_count > 0) {

                        score += (length == 3)
                            ? weights3[ai_count]
                            : weights4[ai_count];
                    }
                    else if (opponent_count > 0) {

                        score -= (length == 3)
                            ? weights3[opponent_count]
                            : weights4[opponent_count];
                    }
                }
            }
        }
    }

    return score;
}

}


// ==================== DiamondMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(
    string name,
    char symbol
)
    : Player<char>(move(name), symbol, PlayerType::AI) {
}


char DiamondMinimaxPlayer::opponent_symbol() const {

    return (this->symbol == 'X') ? 'O' : 'X';
}


int DiamondMinimaxPlayer::minimax(
    Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    Player<char> self_probe(
        this->name,
        this->symbol,
        PlayerType::AI
    );

    Player<char> opp_probe(
        "Opponent",
        opponent_symbol(),
        PlayerType::HUMAN
    );

    if (sim_board.is_win(self_probe)) {
        return 10000 - depth;
    }

    if (sim_board.is_win(opp_probe)) {
        return depth - 10000;
    }

    if (sim_board.is_draw(self_probe)) {
        return 0;
    }

    const int MAX_DEPTH = 3;

    if (depth >= MAX_DEPTH) {

        return evaluate_diamond_board(
            sim_board,
            this->symbol,
            opponent_symbol()
        );
    }

    if (is_maximizing) {

        int best_score = numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth + 1,
                false
            );

            sim_board.undo_move(move);

            best_score = max(best_score, score);
        }

        return best_score;
    }
    else {

        int best_score = numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth + 1,
                true
            );

            sim_board.undo_move(move);

            best_score = min(best_score, score);
        }

        return best_score;
    }
}


optional<Move<char>> DiamondMinimaxPlayer::choose_move() {

    const Board<char>* current_board = this->get_board_ptr();

    if (!current_board) {
        return nullopt;
    }

    unique_ptr<Board<char>> sim_board = current_board->clone();

    if (!sim_board) {
        return nullopt;
    }

    vector<Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) {
        return nullopt;
    }

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {

        if (!sim_board->update_board(move)) {
            continue;
        }

        int score = minimax(
            *sim_board,
            1,
            false
        );

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : ConsoleUI<char>(3) {
}


void DiamondConsoleUI::display_board_matrix(
    const vector<vector<char>>& matrix
) const {

    cout << "\n";

    for (int x = 0; x < 9; ++x) {

        int spaces = abs(4 - x) * 4;

        cout << string(spaces, ' ');
        cout << x << " | ";

        for (int y = 0; y < 9; ++y) {

            if (diamond_cell_valid(x, y)) {

                cout << "[" << matrix[x][y] << "]";
                cout << "(" << y << ") ";
            }
        }

        cout << "\n";
    }

    cout << endl;
}


array<shared_ptr<Player<char>>, 2>
DiamondConsoleUI::setup_players() {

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
            return make_shared<DiamondMinimaxPlayer>(name, symbol);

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


optional<Move<char>>
DiamondConsoleUI::get_human_move(const Player<char>& player) {

    int x, y;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol()
         << "), enter x and y (0 to 8): ";

    while (!(cin >> x >> y) || !diamond_cell_valid(x, y)) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        cout << "Invalid coordinates. Enter valid Diamond coordinates: ";
    }

    return Move<char>(x, y, player.get_symbol());
}
