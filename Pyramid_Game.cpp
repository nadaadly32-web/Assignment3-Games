#include "Pyramid_Game.h"

#include <cctype>
#include <iostream>
#include <limits>

// ==================================================
//                  PYRAMID BOARD
// ==================================================

// ==================== Constructor ====================

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {

    // Top row: only the middle cell is valid
    board[0][0] = INVALID;
    board[0][1] = INVALID;
    board[0][3] = INVALID;
    board[0][4] = INVALID;

    // Middle row: only three middle cells are valid
    board[1][0] = INVALID;
    board[1][4] = INVALID;
}

// ==================== Check Valid Cell ====================

bool PyramidBoard::is_valid_cell(int row, int col) const {

    return in_bounds(row, col) && board[row][col] != INVALID;
}

// ==================== Update Board ====================

bool PyramidBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    char symbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol()))
    );

    // Reject invalid or occupied cells
    if (!is_valid_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    // Place the player's mark
    board[x][y] = symbol;

    n_moves++;

    return true;
}

// ==================== Undo Move ====================

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;

    n_moves--;

    return true;
}

// ==================== Check Win ====================

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {

    char symbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(player.get_symbol()))
    );

    // Check horizontal line in the middle row
    if (board[1][1] == symbol &&
        board[1][2] == symbol &&
        board[1][3] == symbol) {
        return true;
    }

    // Check horizontal lines in the bottom row
    for (int col = 0; col <= 2; col++) {

        if (board[2][col] == symbol &&
            board[2][col + 1] == symbol &&
            board[2][col + 2] == symbol) {
            return true;
        }
    }

    // Check vertical line
    if (board[0][2] == symbol &&
        board[1][2] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    // Check diagonal from top to bottom-left
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    // Check diagonal from top to bottom-right
    if (board[0][2] == symbol &&
        board[1][3] == symbol &&
        board[2][4] == symbol) {
        return true;
    }

    return false;
}

// ==================== Check Draw ====================

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves >= 9;
}

// ==================== Get Valid Moves ====================

std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; row++) {

        for (int col = 0; col < 5; col++) {

            if (is_valid_cell(row, col) && board[row][col] == BLANK) {

                moves.push_back(bgf::Move<char>(row, col, symbol));
            }
        }
    }

    return moves;
}

// ==================== Clone ====================

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {

    return std::make_unique<PyramidBoard>(*this);
}


// ==================================================
//                PYRAMID AI PLAYER
// ==================================================

// ==================== Constructor ====================

PyramidAIPlayer::PyramidAIPlayer(
    const std::string& name,
    char symbol
)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// ==================== Minimax Algorithm ====================

int PyramidAIPlayer::minimax(
    bgf::Board<char>& currentBoard,
    char aiSymbol,
    char opponentSymbol,
    bool maximizing,
    int depth
) const {

    bgf::Player<char> aiPlayer(
        "AI", aiSymbol, bgf::PlayerType::AI
    );

    bgf::Player<char> opponentPlayer(
        "Opponent", opponentSymbol, bgf::PlayerType::HUMAN
    );

    // AI wins
    if (currentBoard.is_win(aiPlayer)) {
        return 10 - depth;
    }

    // Opponent wins
    if (currentBoard.is_win(opponentPlayer)) {
        return depth - 10;
    }

    // Draw
    if (currentBoard.is_draw(aiPlayer)) {
        return 0;
    }

    char currentSymbol = maximizing ? aiSymbol : opponentSymbol;

    std::vector<bgf::Move<char>> moves =
        currentBoard.get_valid_moves(currentSymbol);

    if (moves.empty()) {
        return 0;
    }

    // Maximizing: AI tries to get the highest score
    if (maximizing) {

        int bestScore = std::numeric_limits<int>::min();

        for (const auto& move : moves) {

            if (!currentBoard.update_board(move)) {
                continue;
            }

            int score = minimax(
                currentBoard,
                aiSymbol,
                opponentSymbol,
                false,
                depth + 1
            );

            currentBoard.undo_move(move);

            if (score > bestScore) {
                bestScore = score;
            }
        }

        return bestScore;
    }

    // Minimizing: Opponent tries to get the lowest score
    else {

        int bestScore = std::numeric_limits<int>::max();

        for (const auto& move : moves) {

            if (!currentBoard.update_board(move)) {
                continue;
            }

            int score = minimax(
                currentBoard,
                aiSymbol,
                opponentSymbol,
                true,
                depth + 1
            );

            currentBoard.undo_move(move);

            if (score < bestScore) {
                bestScore = score;
            }
        }

        return bestScore;
    }
}

// ==================== Choose Move ====================

std::optional<bgf::Move<char>>
PyramidAIPlayer::choose_move() {

    // Check if the AI has a board
    if (get_board_ptr() == nullptr) {
        return std::nullopt;
    }

    // Create a copy of the current board
    std::unique_ptr<bgf::Board<char>> simulatedBoard =
        get_board_ptr()->clone();

    if (!simulatedBoard) {
        return std::nullopt;
    }

    char aiSymbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(symbol))
    );

    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';

    // Get all available moves
    std::vector<bgf::Move<char>> moves =
        simulatedBoard->get_valid_moves(aiSymbol);

    if (moves.empty()) {
        return std::nullopt;
    }

    int bestScore = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> bestMove = std::nullopt;

    // Try every possible move
    for (const auto& move : moves) {

        if (!simulatedBoard->update_board(move)) {
            continue;
        }

        int score = minimax(
            *simulatedBoard,
            aiSymbol,
            opponentSymbol,
            false,
            1
        );

        simulatedBoard->undo_move(move);

        if (score > bestScore) {

            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}


// ==================================================
//                    PYRAMID UI
// ==================================================

// ==================== Constructor ====================

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

// ==================== Display Pyramid ====================

void PyramidUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix
) const {

    std::cout << "\n";

    // Top row
    std::cout << "             "
              << matrix[0][2] << "\n";

    // Middle row
    std::cout << "          "
              << matrix[1][1] << "   "
              << matrix[1][2] << "   "
              << matrix[1][3] << "\n";

    // Bottom row
    std::cout << "       ";

    for (int col = 0; col < 5; col++) {

        std::cout << matrix[2][col] << "   ";
    }

    std::cout << "\n\n";
}

// ==================== Setup Players ====================

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        char symbol = (i == 0) ? 'X' : 'O';

        std::string name = prompt_player_name(
            i == 0 ? "Player 1" : "Player 2"
        );

        bgf::PlayerType type = prompt_player_type(
            i == 0 ? "Player 1" : "Player 2"
        );

        if (type == bgf::PlayerType::HUMAN) {

            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }

        else if (type == bgf::PlayerType::RANDOM) {

            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        else {

            players[i] = std::make_shared<PyramidAIPlayer>(
                name, symbol
            );
        }
    }

    return players;
}

// ==================== Get Human Move ====================

std::optional<bgf::Move<char>>
PyramidUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;

    while (true) {

        std::cout << player.get_name()
                  << " (" << player.get_symbol() << ")"
                  << ", enter row and column (0-based): ";

        if (!(std::cin >> row >> col)) {

            std::cout << "Invalid input. Please enter numbers.\n";

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            continue;
        }

        // Check whether the entered position is a legal move
        const bgf::Board<char>* currentBoard = player.get_board_ptr();

        if (currentBoard == nullptr) {
            return std::nullopt;
        }

        std::vector<bgf::Move<char>> validMoves =
            currentBoard->get_valid_moves(player.get_symbol());

        for (const auto& move : validMoves) {

            if (move.get_x() == row && move.get_y() == col) {

                return bgf::Move<char>(
                    row, col, player.get_symbol()
                );
            }
        }

        std::cout << "Invalid or occupied position. Try again.\n";
    }
}