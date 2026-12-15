#include "Pyramid_Game.h"

#include <cctype>
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    // Top row: only the middle cell is valid
    for (int c : { 0, 1, 3, 4 }) board[0][c] = INVALID;
    // Middle row: only the three middle cells are valid
    for (int c : { 0, 4 }) board[1][c] = INVALID;
}

bool PyramidBoard::is_valid_cell(int row, int col) const {
    return in_bounds(row, col) && board[row][col] != INVALID;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char symbol = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    // Reject invalid or occupied cells
    if (!is_valid_cell(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));

    // Horizontal line in the middle row
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;

    // Horizontal lines in the bottom row
    for (int col = 0; col <= 2; col++)
        if (board[2][col] == s && board[2][col + 1] == s && board[2][col + 2] == s)
            return true;

    // Vertical line, then the two diagonals from the top cell
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves >= 9;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; row++)
        for (int col = 0; col < 5; col++)
            if (is_valid_cell(row, col) && board[row][col] == BLANK)
                moves.push_back(bgf::Move<char>(row, col, symbol));

    return moves;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

// ==================== PyramidAIPlayer ====================

PyramidAIPlayer::PyramidAIPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int PyramidAIPlayer::minimax(bgf::Board<char>& currentBoard, char aiSymbol,
                             char opponentSymbol, bool maximizing, int depth) const {
    // is_win() takes a Player reference, not a symbol
    bgf::Player<char> aiPlayer("AI", aiSymbol, bgf::PlayerType::AI);
    bgf::Player<char> opponentPlayer("Opponent", opponentSymbol, bgf::PlayerType::HUMAN);

    if (currentBoard.is_win(aiPlayer))       return 10 - depth;   // AI wins
    if (currentBoard.is_win(opponentPlayer)) return depth - 10;   // Opponent wins
    if (currentBoard.is_draw(aiPlayer))      return 0;            // Draw

    auto moves = currentBoard.get_valid_moves(maximizing ? aiSymbol : opponentSymbol);
    if (moves.empty()) return 0;

    // Maximizing: AI wants the highest score; minimizing: opponent wants the lowest
    int bestScore = maximizing ? std::numeric_limits<int>::min()
                               : std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        if (!currentBoard.update_board(move)) continue;

        int score = minimax(currentBoard, aiSymbol, opponentSymbol, !maximizing, depth + 1);

        currentBoard.undo_move(move);

        if (maximizing ? score > bestScore : score < bestScore)
            bestScore = score;
    }
    return bestScore;
}

std::optional<bgf::Move<char>> PyramidAIPlayer::choose_move() {
    if (get_board_ptr() == nullptr) return std::nullopt;

    // Copy of the current board for simulation
    auto simulatedBoard = get_board_ptr()->clone();
    if (!simulatedBoard) return std::nullopt;

    char aiSymbol = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';

    auto moves = simulatedBoard->get_valid_moves(aiSymbol);
    if (moves.empty()) return std::nullopt;

    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {
        if (!simulatedBoard->update_board(move)) continue;

        int score = minimax(*simulatedBoard, aiSymbol, opponentSymbol, false, 1);

        simulatedBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

// ==================== PyramidUI ====================

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n"
              << "             " << matrix[0][2] << "\n"
              << "          " << matrix[1][1] << "   " << matrix[1][2] << "   " << matrix[1][3] << "\n"
              << "       ";

    for (int col = 0; col < 5; col++)
        std::cout << matrix[2][col] << "   ";

    std::cout << "\n\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string label = (i == 0) ? "Player 1" : "Player 2";

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        else
            players[i] = std::make_shared<PyramidAIPlayer>(name, symbol);
    }
    return players;
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << ")"
                  << ", enter row and column (0-based): ";

        if (!(std::cin >> row >> col)) {
            std::cout << "Invalid input. Please enter numbers.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        // Check whether the entered position is a legal move
        const bgf::Board<char>* currentBoard = player.get_board_ptr();
        if (currentBoard == nullptr) return std::nullopt;

        for (const auto& move : currentBoard->get_valid_moves(player.get_symbol()))
            if (move.get_x() == row && move.get_y() == col)
                return bgf::Move<char>(row, col, player.get_symbol());

        std::cout << "Invalid or occupied position. Try again.\n";
    }
}
