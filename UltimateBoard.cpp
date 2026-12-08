#include "UltimateBoard.h"

using namespace std;

// Constructor
UltimateBoard::UltimateBoard()
    : bgf::Board<char>(9, 9, EMPTY)
{
    for (auto& row : winners) {
        row.fill(EMPTY);
    }
}

// Check if a small board has a winner
bool UltimateBoard::checkSmallBoardWin(
    int boardRow, int boardCol, char symbol) const
{
    int startRow = boardRow * 3;
    int startCol = boardCol * 3;

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[startRow + i][startCol] == symbol &&
            board[startRow + i][startCol + 1] == symbol &&
            board[startRow + i][startCol + 2] == symbol) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[startRow][startCol + j] == symbol &&
            board[startRow + 1][startCol + j] == symbol &&
            board[startRow + 2][startCol + j] == symbol) {
            return true;
        }
    }

    // Check main diagonal
    if (board[startRow][startCol] == symbol &&
        board[startRow + 1][startCol + 1] == symbol &&
        board[startRow + 2][startCol + 2] == symbol) {
        return true;
    }

    // Check opposite diagonal
    if (board[startRow][startCol + 2] == symbol &&
        board[startRow + 1][startCol + 1] == symbol &&
        board[startRow + 2][startCol] == symbol) {
        return true;
    }

    return false;
}

// Check if a small board is full
bool UltimateBoard::isSmallBoardFull(int boardRow, int boardCol) const
{
    int startRow = boardRow * 3;
    int startCol = boardCol * 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[startRow + i][startCol + j] == EMPTY) {
                return false;
            }
        }
    }

    return true;
}

// Check if the player can choose any small board
bool UltimateBoard::isFreeChoice() const
{
    if (forcedBoard == -1) {
        return true;
    }

    int row = forcedBoard / 3;
    int col = forcedBoard % 3;

    return winners[row][col] != EMPTY;
}

// Check if a player has won the large board
bool UltimateBoard::isLargeBoardWin(char symbol) const
{
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (winners[i][0] == symbol &&
            winners[i][1] == symbol &&
            winners[i][2] == symbol) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (winners[0][j] == symbol &&
            winners[1][j] == symbol &&
            winners[2][j] == symbol) {
            return true;
        }
    }

    // Check main diagonal
    if (winners[0][0] == symbol &&
        winners[1][1] == symbol &&
        winners[2][2] == symbol) {
        return true;
    }

    // Check opposite diagonal
    if (winners[0][2] == symbol &&
        winners[1][1] == symbol &&
        winners[2][0] == symbol) {
        return true;
    }

    return false;
}

// Update the board after a move
bool UltimateBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    // Check boundaries
    if (!in_bounds(x, y)) {
        return false;
    }

    // Check if the cell is empty
    if (board[x][y] != EMPTY) {
        return false;
    }

    int boardRow = x / 3;
    int boardCol = y / 3;

    // Check if the small board is already finished
    if (winners[boardRow][boardCol] != EMPTY) {
        return false;
    }

    int currentBoard = boardRow * 3 + boardCol;

    // Check forced board rule
    if (!isFreeChoice() && currentBoard != forcedBoard) {
        return false;
    }

    // Place the symbol
    board[x][y] = symbol;
    n_moves++;

    // Check if the small board has a winner
    if (checkSmallBoardWin(boardRow, boardCol, symbol)) {
        winners[boardRow][boardCol] = symbol;
    }
    // Otherwise, check if the small board is full
    else if (isSmallBoardFull(boardRow, boardCol)) {
        winners[boardRow][boardCol] = DRAW;
    }

    // Determine the next forced board
    forcedBoard = (x % 3) * 3 + (y % 3);

    // If the next forced board is finished, allow free choice
    if (isFreeChoice()) {
        forcedBoard = -1;
    }

    return true;
}

// Check if the player has won the game
bool UltimateBoard::is_win(const bgf::Player<char>& player) const
{
    return isLargeBoardWin(player.get_symbol());
}

// Check if the game is a draw
bool UltimateBoard::is_draw(const bgf::Player<char>& player) const
{
    if (isLargeBoardWin('X') || isLargeBoardWin('O')) {
        return false;
    }

    return get_valid_moves(player.get_symbol()).empty();
}

// Get all valid moves
vector<bgf::Move<char>>
UltimateBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    bool freeChoice = isFreeChoice();

    for (int x = 0; x < 9; x++) {
        for (int y = 0; y < 9; y++) {

            int boardRow = x / 3;
            int boardCol = y / 3;

            int currentBoard = boardRow * 3 + boardCol;

            // Skip finished small boards
            if (winners[boardRow][boardCol] != EMPTY) {
                continue;
            }

            // Follow the forced board rule
            if (!freeChoice && currentBoard != forcedBoard) {
                continue;
            }

            // Add empty cells
            if (board[x][y] == EMPTY) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }

    return moves;
}

// Create a copy of the board
unique_ptr<bgf::Board<char>> UltimateBoard::clone() const
{
    return make_unique<UltimateBoard>(*this);
}

// Get the status of a small board
char UltimateBoard::get_small_board_status(
    int boardRow, int boardCol) const
{
    if (boardRow < 0 || boardRow >= 3 ||
        boardCol < 0 || boardCol >= 3) {
        return EMPTY;
    }

    return winners[boardRow][boardCol];
}

// Get the contents of a specific cell in a small board
char UltimateBoard::get_small_cell(
    int boardRow, int boardCol,
    int cellRow, int cellCol) const
{
    if (boardRow < 0 || boardRow >= 3 ||
        boardCol < 0 || boardCol >= 3 ||
        cellRow < 0 || cellRow >= 3 ||
        cellCol < 0 || cellCol >= 3) {
        return EMPTY;
    }

    int x = boardRow * 3 + cellRow;
    int y = boardCol * 3 + cellCol;

    return board[x][y];
}

// Get the currently forced small board
optional<pair<int, int>> UltimateBoard::get_forced_board() const
{
    if (isFreeChoice()) {
        return nullopt;
    }

    return make_pair(forcedBoard / 3, forcedBoard % 3);
}

// Check if a small board is still active
bool UltimateBoard::is_small_board_active(
    int boardRow, int boardCol) const
{
    if (boardRow < 0 || boardRow >= 3 ||
        boardCol < 0 || boardCol >= 3) {
        return false;
    }

    return winners[boardRow][boardCol] == EMPTY;
}