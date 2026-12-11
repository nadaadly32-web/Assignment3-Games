#include "Ultimate_XO.h"
#include <iostream>
#include <limits>
using namespace std;

//        ========== UltimateBoard ==========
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

//        ========== UltimateUI ==========
UltimateConsoleUI::UltimateConsoleUI()
    : ConsoleUI<char>(3)
{
}

void UltimateConsoleUI::display_message(const string& message)
{
    cout << message << endl;
}

PlayerType UltimateConsoleUI::choose_type(const string& label)
{
    int choice;

    cout << "Choose " << label << " type:\n"
         << "1. Human\n"
         << "2. Random Computer\n> ";

    while (!(cin >> choice) || choice < 1 || choice > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2)
        return PlayerType::RANDOM;

    return PlayerType::HUMAN;
}

array<shared_ptr<Player<char>>, 2>
UltimateConsoleUI::setup_players()
{
    string name1 = prompt_player_name("Player X");
    PlayerType type1 = choose_type("Player X");

    string name2 = prompt_player_name("Player O");
    PlayerType type2 = choose_type("Player O");

    shared_ptr<Player<char>> p1;
    shared_ptr<Player<char>> p2;

    if (type1 == PlayerType::RANDOM)
        p1 = make_shared<RandomPlayer<char>>(name1, 'X');
    else
        p1 = make_shared<Player<char>>(name1, 'X', type1);

    if (type2 == PlayerType::RANDOM)
        p2 = make_shared<RandomPlayer<char>>(name2, 'O');
    else
        p2 = make_shared<Player<char>>(name2, 'O', type2);

    return { p1, p2 };
}

optional<Move<char>>
UltimateConsoleUI::get_human_move(const Player<char>& player)
{
    const Board<char>* base_ptr = player.get_board_ptr();

    const UltimateBoard* ub =
        dynamic_cast<const UltimateBoard*>(base_ptr);

    if (!ub)
        return nullopt;

    int br, bc;
    int r, c;

    auto forced = ub->get_forced_board();

    if (forced.has_value())
    {
        br = forced->first;
        bc = forced->second;

        cout << "\nYou must play in small board ("
             << br << ", " << bc << ")\n";
    }
    else
    {
        cout << "\n" << player.get_name()
             << " (" << player.get_symbol() << ")\n";

        cout << "Choose small board (row col 0-2): ";

        while (!(cin >> br >> bc) ||
               br < 0 || br > 2 ||
               bc < 0 || bc > 2)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Enter numbers 0-2: ";
        }
    }

    cout << "Choose cell (row col 0-2): ";

    while (!(cin >> r >> c) ||
           r < 0 || r > 2 ||
           c < 0 || c > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Enter numbers 0-2: ";
    }

    int x = br * 3 + r;
    int y = bc * 3 + c;

    return Move<char>(x, y, player.get_symbol());
}

void UltimateConsoleUI::display_board_matrix(
    const vector<vector<char>>& m) const
{
    if (m.size() != 9)
        return;

    for (int r = 0; r < 9; r++)
        if (m[r].size() != 9)
            return;

    string thick = "     ++===+===+===++===+===+===++===+===+===++\n";
    string thin  = "     ||---+---+---||---+---+---||---+---+---||\n";

    cout << "\n     ========== ULTIMATE TIC TAC TOE =========\n\n";

    // Column numbers
    cout << "        0   1   2    3   4   5    6   7   8\n";

    for (int r = 0; r < 9; r++)
    {
        // Double line before each group of 3 rows
        if (r % 3 == 0)
            cout << thick;
        else
            cout << thin;

        // Row number
        cout << "  " << r << "  ||";

        for (int c = 0; c < 9; c++)
        {
            cout << " " << m[r][c] << " ";

            // Double wall after each group of 3 columns
            if (c % 3 == 2)
                cout << "||";
            else
                cout << "|";
        }

        cout << "\n";
    }

    cout << thick << "\n";
}