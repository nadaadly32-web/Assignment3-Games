#include "FourByFour_Game.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>


// ==================== FourByFourBoard ====================

// Constructor

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {

    // Initial positions according to the assignment

    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';

    // Eight tokens are initially placed on the board

    n_moves = 8;
}


// ==================== Update Board ====================

bool FourByFourBoard::update_board(
    const bgf::Move<char>& move) {

    // A movement must have a source position

    if (!move.has_origin()) {
        return false;
    }

    int toX = move.get_x();
    int toY = move.get_y();

    int fromX = move.get_from_x().value();
    int fromY = move.get_from_y().value();

    char symbol = move.get_symbol();

    // Check that both positions are inside the board

    if (!in_bounds(fromX, fromY) ||
        !in_bounds(toX, toY)) {

        return false;
    }

    // The source must contain the current player's token

    if (board[fromX][fromY] != symbol) {
        return false;
    }

    // The destination must be empty

    if (board[toX][toY] != BLANK) {
        return false;
    }

    // Check horizontal or vertical adjacency

    int distance = std::abs(toX - fromX) +
                   std::abs(toY - fromY);

    if (distance != 1) {
        return false;
    }

    // Perform the movement

    board[fromX][fromY] = BLANK;
    board[toX][toY] = symbol;

    // Count the successful movement

    ++movesWithoutWin;

    return true;
}


// ==================== Undo Move ====================

bool FourByFourBoard::undo_move(
    const bgf::Move<char>& move) {

    if (!move.has_origin()) {
        return false;
    }

    int toX = move.get_x();
    int toY = move.get_y();

    int fromX = move.get_from_x().value();
    int fromY = move.get_from_y().value();

    char symbol = move.get_symbol();

    // Check board boundaries

    if (!in_bounds(fromX, fromY) ||
        !in_bounds(toX, toY)) {

        return false;
    }

    // Check that the movement can be reversed

    if (board[toX][toY] != symbol ||
        board[fromX][fromY] != BLANK) {

        return false;
    }

    // Restore the original board positions

    board[toX][toY] = BLANK;
    board[fromX][fromY] = symbol;

    // Restore the movement counter

    if (movesWithoutWin > 0) {
        --movesWithoutWin;
    }

    return true;
}


// ==================== Check Win ====================

bool FourByFourBoard::is_win(
    const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    // Four directions:
    // Horizontal, vertical, diagonal down-right,
    // diagonal down-left

    const int dx[] = { 0, 1, 1, 1 };
    const int dy[] = { 1, 0, 1, -1 };

    for (int row = 0; row < 4; ++row) {

        for (int col = 0; col < 4; ++col) {

            // Start only from the player's token

            if (board[row][col] != symbol) {
                continue;
            }

            for (int direction = 0;
                 direction < 4;
                 ++direction) {

                // Calculate the third cell

                int endRow = row + 2 * dx[direction];
                int endCol = col + 2 * dy[direction];

                // Skip if the third cell is outside the board

                if (!in_bounds(endRow, endCol)) {
                    continue;
                }

                // Calculate the middle cell

                int middleRow = row + dx[direction];
                int middleCol = col + dy[direction];

                // Check the three consecutive tokens

                if (board[middleRow][middleCol] == symbol &&
                    board[endRow][endCol] == symbol) {

                    return true;
                }
            }
        }
    }

    return false;
}


// ==================== Check Draw ====================

bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player) const {

    // The game is a draw after 50 successful moves
    // without a winner.

    return movesWithoutWin >= MAX_MOVES;
}


// ==================== Clone Board ====================

std::unique_ptr<bgf::Board<char>>
FourByFourBoard::clone() const {

    // Copy the board and all its data members,
    // including movesWithoutWin.

    return std::make_unique<FourByFourBoard>(*this);
}


// ==================== Get Valid Moves ====================

std::vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    // Up, down, left, right

    const int dx[] = { -1, 1, 0, 0 };
    const int dy[] = { 0, 0, -1, 1 };

    for (int row = 0; row < 4; ++row) {

        for (int col = 0; col < 4; ++col) {

            // Find the current player's tokens

            if (board[row][col] != symbol) {
                continue;
            }

            // Check the four adjacent directions

            for (int direction = 0;
                 direction < 4;
                 ++direction) {

                int newRow = row + dx[direction];
                int newCol = col + dy[direction];

                // The destination must be inside the board
                // and must be empty

                if (in_bounds(newRow, newCol) &&
                    board[newRow][newCol] == BLANK) {

                    moves.emplace_back(
                        newRow,
                        newCol,
                        symbol,
                        row,
                        col
                    );
                }
            }
        }
    }

    return moves;
}


// ==================== FourByFourAIPlayer ====================

// Constructor

FourByFourAIPlayer::FourByFourAIPlayer(
    std::string name,
    char symbol)

    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI) {
}


// Get the opponent's symbol

char FourByFourAIPlayer::opponent_symbol() const {

    return (this->symbol == 'X') ? 'O' : 'X';
}


// ==================== AI Choose Move ====================

std::optional<bgf::Move<char>>
FourByFourAIPlayer::choose_move() {

    // Get the original game board

    const bgf::Board<char>* originalBoard =
        this->get_board_ptr();

    if (!originalBoard) {
        return std::nullopt;
    }

    // Create a separate board for simulation

    std::unique_ptr<bgf::Board<char>> simBoard =
        originalBoard->clone();

    if (!simBoard) {
        return std::nullopt;
    }

    // Get all possible AI movements

    std::vector<bgf::Move<char>> candidates =
        simBoard->get_valid_moves(this->symbol);

    if (candidates.empty()) {
        return std::nullopt;
    }

    // Temporary players used because is_win()
    // receives a Player reference, not a symbol.

    bgf::Player<char> selfProbe(
        "AI",
        this->symbol,
        bgf::PlayerType::AI
    );

    bgf::Player<char> opponentProbe(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN
    );

    int bestScore = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> bestMove = std::nullopt;


    // Evaluate every possible AI movement

    for (const auto& move : candidates) {

        // Try the AI movement

        if (!simBoard->update_board(move)) {
            continue;
        }

        int score = 0;

        // Check if the AI wins immediately

        if (simBoard->is_win(selfProbe)) {

            score = 1000;
        }
        else {

            // Get the opponent's possible movements

            std::vector<bgf::Move<char>> opponentMoves =
                simBoard->get_valid_moves(opponent_symbol());

            int opponentThreats = 0;

            // Test every possible opponent movement

            for (const auto& opponentMove : opponentMoves) {

                if (simBoard->update_board(opponentMove)) {

                    // Check whether the opponent can win

                    if (simBoard->is_win(opponentProbe)) {
                        ++opponentThreats;
                    }

                    // Restore the simulated board

                    simBoard->undo_move(opponentMove);
                }
            }

            // Penalize moves that allow immediate opponent wins

            score = -100 * opponentThreats;

            // Prefer destinations closer to the center

            int row = move.get_x();
            int col = move.get_y();

            score += 6 - std::abs(2 * row - 3)
                       - std::abs(2 * col - 3);
        }

        // Restore the board after testing this candidate

        simBoard->undo_move(move);

        // Save the best movement

        if (score > bestScore) {

            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}


// ==================== FourByFourConsoleUI ====================

// Constructor

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


// ==================== Read Cell ====================

void FourByFourConsoleUI::read_cell(
    const std::string& prompt,
    int& row,
    int& col) {

    std::cout << prompt;

    while (!(std::cin >> row >> col) ||
           row < 0 || row > 3 ||
           col < 0 || col > 3) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout
            << "Invalid input. Enter two values from 0 to 3: ";
    }
}


// ==================== Setup Players ====================

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {

    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:

            return std::make_shared<bgf::RandomPlayer<char>>(
                name,
                symbol
            );

        case bgf::PlayerType::AI:

            return std::make_shared<FourByFourAIPlayer>(
                name,
                symbol
            );

        case bgf::PlayerType::HUMAN:
        default:

            return std::make_shared<bgf::Player<char>>(
                name,
                symbol,
                bgf::PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


// ==================== Get Human Move ====================

std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int fromX, fromY;
    int toX, toY;

    std::cout << "\n"
              << player.get_name()
              << " (" << player.get_symbol() << ")\n";

    // Read the source position

    read_cell(
        "Enter source row and column: ",
        fromX,
        fromY
    );

    // Read the destination position

    read_cell(
        "Enter destination row and column: ",
        toX,
        toY
    );

    // Create a movement containing destination and source

    return bgf::Move<char>(
        toX,
        toY,
        player.get_symbol(),
        fromX,
        fromY
    );
}