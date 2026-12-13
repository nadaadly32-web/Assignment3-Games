#include "FourInRow_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;
using namespace bgf;


//           ========== FourInRowBoard ==========
FourInRowBoard::FourInRowBoard() : Board<char>(6, 7, BLANK) {}

bool FourInRowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= columns)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    //finding the lowest available cell
    for (int i = rows - 1; i >= 0; i--) {
        if (board[i][col] == BLANK) {
            board[i][col] = symbol;
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInRowBoard::undo_move(const Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col)) //in_bounds -> fn at board framework
        return false;

    if (board[row][col] != symbol)
        return false;

    //only removing the topmost piece in the column
    for (int i = 0; i < row; i++) {
        if (board[i][col] != BLANK)
            return false;
    }

    board[row][col] = BLANK;
    n_moves--;

    return true;
}


bool FourInRowBoard::is_win(const Player<char>& player) const {

    char symbol = player.get_symbol();

    //horizontal
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j <= columns - 4; j++) {

            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol &&
                board[i][j + 3] == symbol)
                return true;
        }
    }

    //vertical
    for (int i = 0; i <= rows - 4; i++) {
        for (int j = 0; j < columns; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol &&
                board[i + 3][j] == symbol)
                return true;
        }
    }

    //main diagonal
    for (int i = 0; i <= rows - 4; i++) {
        for (int j = 0; j <= columns - 4; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol &&
                board[i + 3][j + 3] == symbol)
                return true;
        }
    }

    //other diagonal
    for (int i = 0; i <= rows - 4; i++) {
        for (int j = 3; j < columns; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol &&
                board[i + 3][j - 3] == symbol)
                return true;
        }
    }

    return false;
}


bool FourInRowBoard::is_draw(const Player<char>& player) const {

    return n_moves == rows * columns && !is_win(player);
}


unique_ptr<Board<char>> FourInRowBoard::clone() const {

    return make_unique<FourInRowBoard>(*this);
}


vector<Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int col = 0; col < columns; col++) {
        for (int row = rows - 1; row >= 0; row--) {
            if (board[row][col] == BLANK) {
                moves.push_back(Move<char>(row, col, symbol));
                break;
            }
        }
    }
    return moves;
}

//          ========== FourInRowMinimaxPlayer ==========
FourInRowMinimaxPlayer::FourInRowMinimaxPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {

    opponent_symbol = (symbol == 'X') ? 'O' : 'X';
}


int FourInRowMinimaxPlayer::evaluate_board(FourInRowBoard& board) {
    int score = 0;

    for (int i = 0; i < 6; i++) {
        if (board.get_cell(i, 3) == symbol)
            score += 3;

        else if (board.get_cell(i, 3) == opponent_symbol)
            score -= 3;
    }

    // Check groups of four cells
    int dx[4] = {0, 1, 1, 1};
    int dy[4] = {1, 0, 1, -1};

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            for (int d = 0; d < 4; d++) {
                int own = 0; //number of ai symbols
                int opp = 0;
                int empty = 0;

                for (int k = 0; k < 4; k++) {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (x < 0 || x >= 6 || y < 0 || y >= 7) {
                        empty = -1;
                        break;
                    }

                    if (board.get_cell(x, y) == symbol)
                        own++;

                    else if (board.get_cell(x, y) == opponent_symbol)
                        opp++;

                    else
                        empty++;
                }

                if (empty == -1)
                    continue;

                if (opp == 0) {
                    if (own == 3) score += 100;
                    else if (own == 2) score += 10;
                }

                if (own == 0) {
                    if (opp == 3) score -= 100;
                    else if (opp == 2) score -= 10;
                }
            }
        }
    }
    return score;
}

int FourInRowMinimaxPlayer::minimax(
    FourInRowBoard& board, int depth, bool isMaximizing) {
    //2 temporary players:
    Player<char> self("AI", symbol, PlayerType::AI);
    Player<char> opponent("Opponent", opponent_symbol, PlayerType::HUMAN);

    if (board.is_win(self))
        return 100000;

    if (board.is_win(opponent))
        return -100000;

    if (board.is_draw(self))
        return 0;

    if (depth == 4)
        return evaluate_board(board);


    if (isMaximizing) {
        int bestScore = numeric_limits<int>::min();

        vector<Move<char>> moves = board.get_valid_moves(symbol);

        for (auto move : moves) {
            board.update_board(move);
            int score = minimax(board, depth + 1, false);
            board.undo_move(move);
            bestScore = max(bestScore, score);
        }
        return bestScore;
    }

    else {
        int bestScore = numeric_limits<int>::max();
        vector<Move<char>> moves = board.get_valid_moves(opponent_symbol);
        for (auto move : moves) {
            board.update_board(move);
            int score = minimax(board, depth + 1, true);
            board.undo_move(move);
            bestScore = min(bestScore, score);
        }
        return bestScore;
    }
}

optional<Move<char>> FourInRowMinimaxPlayer::choose_move() {
    const FourInRowBoard* originalBoard = dynamic_cast<const FourInRowBoard*>(boardPtr);

    if (!originalBoard)
        return nullopt;

    FourInRowBoard board = *originalBoard;

    vector<Move<char>> moves = board.get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;

    int bestScore = numeric_limits<int>::min();

    optional<Move<char>> bestMove;

    for (auto move : moves) {
        board.update_board(move);
        int score = minimax(board, 1, false);
        board.undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

//          ========== FourInRowConsoleUI ==========

FourInRowConsoleUI::FourInRowConsoleUI() : ConsoleUI<char>(3) {}


array<shared_ptr<Player<char>>, 2> FourInRowConsoleUI::setup_players() {

    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        char symbol = (i == 0) ? 'X' : 'O';

        cout << "\nPlayer " << i + 1 << " (" << symbol << ")\n";

        PlayerType type = prompt_player_type("Player " + to_string(i + 1));

        if (type == PlayerType::HUMAN) {
            string name = prompt_player_name("Player " + to_string(i + 1));
            players[i] = make_shared<Player<char>>(name, symbol, type);
        }

        else if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(
                "Random Player " + to_string(i + 1), symbol);
        }

        else {
            players[i] = make_shared<FourInRowMinimaxPlayer>(
                "AI Player " + to_string(i + 1), symbol);
        }
    }
    return players;
}


optional<Move<char>> FourInRowConsoleUI::get_human_move(const Player<char>& player){
    int col;

    cout << "\n" << player.get_name()<< " (" << player.get_symbol() << ")";

    cout << "\nChoose a column (0-6): ";
    cin >> col;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    if (col < 0 || col > 6)
        return nullopt;

    return Move<char>(0, col, player.get_symbol());
}