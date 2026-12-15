#include "FourByFour_Game.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>

// ==================== FourByFourBoard ====================

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    // Initial positions according to the assignment
    const char top[]    = { 'O', 'X', 'O', 'X' };
    const char bottom[] = { 'X', 'O', 'X', 'O' };
    for (int c = 0; c < 4; ++c) {
        board[0][c] = top[c];
        board[3][c] = bottom[c];
    }
    n_moves = 8;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int toX = move.get_x(), toY = move.get_y();
    int fromX = move.get_from_x().value(), fromY = move.get_from_y().value();
    char symbol = move.get_symbol();

    // Both positions inside the board, source owns the token, destination empty
    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY) ||
        board[fromX][fromY] != symbol || board[toX][toY] != BLANK)
        return false;

    // Horizontal or vertical adjacency only
    if (std::abs(toX - fromX) + std::abs(toY - fromY) != 1) return false;

    board[fromX][fromY] = BLANK;
    board[toX][toY] = symbol;
    ++movesWithoutWin;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int toX = move.get_x(), toY = move.get_y();
    int fromX = move.get_from_x().value(), fromY = move.get_from_y().value();
    char symbol = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY) ||
        board[toX][toY] != symbol || board[fromX][fromY] != BLANK)
        return false;

    board[toX][toY] = BLANK;
    board[fromX][fromY] = symbol;
    if (movesWithoutWin > 0) --movesWithoutWin;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    // Horizontal, vertical, diagonal down-right, diagonal down-left
    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col) {
            if (board[row][col] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int endRow = row + 2 * dx[d], endCol = col + 2 * dy[d];
                if (!in_bounds(endRow, endCol)) continue;

                if (board[row + dx[d]][col + dy[d]] == symbol &&
                    board[endRow][endCol] == symbol)
                    return true;
            }
        }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>&) const {
    return movesWithoutWin >= MAX_MOVES;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    // Up, down, left, right
    const int dx[] = { -1, 1, 0, 0 };
    const int dy[] = { 0, 0, -1, 1 };

    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col) {
            if (board[row][col] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int r = row + dx[d], c = col + dy[d];
                if (in_bounds(r, c) && board[r][c] == BLANK)
                    moves.emplace_back(r, c, symbol, row, col);
            }
        }
    return moves;
}

// ==================== FourByFourAIPlayer ====================

FourByFourAIPlayer::FourByFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char FourByFourAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

std::optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
    const bgf::Board<char>* originalBoard = get_board_ptr();
    if (!originalBoard) return std::nullopt;

    // Separate board for simulation
    auto simBoard = originalBoard->clone();
    if (!simBoard) return std::nullopt;

    auto candidates = simBoard->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    // is_win() takes a Player reference, not a symbol
    bgf::Player<char> selfProbe("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponentProbe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;

    for (const auto& move : candidates) {
        if (!simBoard->update_board(move)) continue;

        int score;
        if (simBoard->is_win(selfProbe)) {
            score = 1000;   // immediate win
        } else {
            // Count opponent replies that win immediately
            int opponentThreats = 0;
            for (const auto& oppMove : simBoard->get_valid_moves(opponent_symbol())) {
                if (simBoard->update_board(oppMove)) {
                    if (simBoard->is_win(opponentProbe)) ++opponentThreats;
                    simBoard->undo_move(oppMove);
                }
            }

            // Penalize risky moves, prefer the center
            score = -100 * opponentThreats
                    + 6 - std::abs(2 * move.get_x() - 3)
                        - std::abs(2 * move.get_y() - 3);
        }

        simBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

// ==================== FourByFourConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

void FourByFourConsoleUI::read_cell(const std::string& prompt, int& row, int& col) {
    std::cout << prompt;
    while (!(std::cin >> row >> col) || row < 0 || row > 3 || col < 0 || col > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two values from 0 to 3: ";
    }
}

std::shared_ptr<bgf::Player<char>>
FourByFourConsoleUI::create_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);

    switch (prompt_player_type(label)) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<FourByFourAIPlayer>(name, symbol);
    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {
    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fromX, fromY, toX, toY;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    read_cell("Enter source row and column: ", fromX, fromY);
    read_cell("Enter destination row and column: ", toX, toY);

    return bgf::Move<char>(toX, toY, player.get_symbol(), fromX, fromY);
}
