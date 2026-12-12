#include "Five_By_Five.h"
#include <iostream>
#include <algorithm>
#include <limits>

// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard() : Board<char>(5, 5, BLANK) {}

bool FiveByFiveBoard::update_board(const Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK){
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_sequences(char symbol) const{
    int count = 0;

    // Four possible directions: Horizontal, Vertical, Diagonal down-right, Diagonal down-left.
    // we don't use the diagonal up-right and diagonal up-left because they are just the reverse of the other two diagonals.
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            // Check only cells containing our symbol
            if (board[i][j] != symbol) {
                continue;
            }

            // Try all four directions
            for (int d = 0; d < 4; d++) {
                int x2 = i + dx[d];
                int y2 = j + dy[d];
                int x3 = i + 2 * dx[d];
                int y3 = j + 2 * dy[d];

                // Check whether the next two cells are inside the board
                if (in_bounds(x2, y2) && in_bounds(x3, y3)) {

                    // Check whether all three cells contain the same symbol
                    if (board[x2][y2] == symbol && board[x3][y3] == symbol) 
                        count++;
                }
            }
        }
    }
    return count;
}


bool FiveByFiveBoard::is_win(const Player<char>& player) const{
    if (n_moves != 24) {
        return false;
    }

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int player_sequences = count_sequences(symbol);
    int opponent_sequences = count_sequences(opponent);
    return player_sequences > opponent_sequences;
}


bool FiveByFiveBoard::is_lose(const Player<char>& player) const{
    if (n_moves != 24) {
        return false;
    }

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int player_sequences = count_sequences(symbol);
    int opponent_sequences = count_sequences(opponent);
    return player_sequences < opponent_sequences;
}


bool FiveByFiveBoard::is_draw(const Player<char>& player) const{
    if (n_moves != 24) {
        return false;
    }

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';
    return count_sequences(symbol) == count_sequences(opponent);
}

vector<Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const{
   vector<Move<char>> moves;
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 5; j++){
            if (board[i][j] == BLANK)
                moves.push_back(Move<char>(i, j, symbol));
        }
    }
    return moves;
}

// ==================== FiveByFiveConsoleUI ====================

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FiveByFiveConsoleUI::setup_players(){
    // ========== Player X ==========

    PlayerType type1 = prompt_player_type("Player X");
    shared_ptr<Player<char>> player1;

    if (type1 == PlayerType::HUMAN){
        string name1 = prompt_player_name("Player X");
        player1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
    }

    else if (type1 == PlayerType::RANDOM) {
        player1 = make_shared<RandomPlayer<char>>("Random Computer X", 'X');
    }

    else if (type1 == PlayerType::AI) {
        player1 =make_shared<FiveByFiveAI>("Smart AI X", 'X');
    }

    // ========== Player O ==========

    PlayerType type2 = prompt_player_type("Player O");
    shared_ptr<Player<char>> player2;

    if (type2 == PlayerType::HUMAN){
        string name2 = prompt_player_name("Player O");
        player2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);
    }

    else if (type2 == PlayerType::RANDOM) {
        player2 = make_shared<RandomPlayer<char>>("Random Computer O", 'O');
    }

    else if (type2 == PlayerType::AI) {
        player2 = make_shared<FiveByFiveAI>("Smart AI O", 'O');
    }

    return {player1, player2};
}

std::optional<Move<char>> FiveByFiveConsoleUI::get_human_move(const Player<char>& player){
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4){
        cin.clear();  //If the user enters something that isn't an integer, cin enters an error state. clear() resets that error state so we can read input again.
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //This removes the remaining characters from the invalid input line.
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return Move<char>(x, y, player.get_symbol());
}

// ==================== FiveByFiveAI ====================


FiveByFiveAI::FiveByFiveAI(string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {}

int FiveByFiveAI::evaluate_board(const FiveByFiveBoard& board) const{

    // Step 1: Identify the AI and opponent symbols
    char aiSymbol = get_symbol();
    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';

    // Step 2: Check whether the game has ended
    if(board.get_n_moves() == 24){
        int aiSequences = board.count_sequences(aiSymbol);
        int opponentSequences = board.count_sequences(opponentSymbol);
        return (aiSequences - opponentSequences) * 1000;
    }

    // Step 3: Initialize the evaluation score
    int score = 0;

    // Four directions: horizontal, vertical, diagonal down-right, diagonal down-left
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    // Step 4: Examine every possible 3-cell window
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 5; j++){
            for (int d = 0; d < 4; d++){
                int x2 = i + dx[d];
                int y2 = j + dy[d];
                int x3 = i + 2 * dx[d];
                int y3 = j + 2 * dy[d];

                // Make sure all three cells are inside the board
                if (!board.in_bounds(x2, y2) || !board.in_bounds(x3, y3)){
                    continue;
                }

                // Count the symbols in this 3-cell window
                int aiCount = 0;
                int opponentCount = 0;

                int x[3] = {i, x2, x3};
                int y[3] = {j, y2, y3};

                for (int k = 0; k < 3; k++){
                    char cell = board.get_cell(x[k], y[k]);
                    if (cell == aiSymbol) {
                        aiCount++;
                    }
                    else if (cell == opponentSymbol) {
                        opponentCount++;
                    }
                }

                // Step 5: Calculate the score of this window
                if (opponentCount == 0) {
                    if (aiCount == 3)
                        score += 100;
                    else if (aiCount == 2)
                        score += 10;
                    else if (aiCount == 1)
                        score += 1;
                }

                else if (aiCount == 0) {
                    if (opponentCount == 3)
                        score -= 100;
                    else if (opponentCount == 2)
                        score -= 10;
                    else if (opponentCount == 1)
                        score -= 1;
                }
            }
        }
    }

    // Step 6: Return the final evaluation
    return score;
}


int FiveByFiveAI::minimax(FiveByFiveBoard board, int depth, bool maximizingPlayer, int alpha, int beta) const {
    // 1. Stopping condition
    if (depth == 0 || board.get_n_moves() == 24) {
        return evaluate_board(board);
    }

    // 2. Determine whose turn it is
    char aiSymbol = get_symbol();
    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';
    char currentSymbol;

    if (maximizingPlayer){
        currentSymbol = aiSymbol;
    }
    else{
        currentSymbol = opponentSymbol;
    }

    // 3. Get all possible moves
    vector<Move<char>> moves = board.get_valid_moves(currentSymbol);
    if (moves.empty()) {
        return evaluate_board(board);
    }

    // 4. AI's turn: maximize the score
    if (maximizingPlayer){
        int bestScore = numeric_limits<int>::min();
        for(const Move<char>& move : moves){
            FiveByFiveBoard simulatedBoard = board;
            simulatedBoard.update_board(move);
            int score = minimax(simulatedBoard, depth - 1, false, alpha, beta);
            bestScore = max(bestScore, score);

            // Update alpha
            alpha = max(alpha, bestScore);

            // Prune unnecessary branches
            if (beta <= alpha) {
                break;
            }
        }
        return bestScore;
    }

    // 5. Opponent's turn: minimize the score
    else{
        int bestScore = numeric_limits<int>::max();
        for (const Move<char>& move : moves){
            FiveByFiveBoard simulatedBoard = board;
            simulatedBoard.update_board(move);
            int score = minimax(simulatedBoard, depth - 1, true, alpha, beta);
            bestScore = min(bestScore, score);

            // Update beta
            beta = min(beta, bestScore);

            // Prune unnecessary branches
            if (beta <= alpha) {
                break;
            }
        }

        return bestScore;
    }
}

std::optional<Move<char>> FiveByFiveAI::choose_move(){
    const Board<char>* board = get_board_ptr();
    if (board == nullptr)
        return std::nullopt;

    const FiveByFiveBoard* currentBoard = dynamic_cast<const FiveByFiveBoard*>(board);

    if (currentBoard == nullptr)
        return std::nullopt;

    vector<Move<char>> moves = currentBoard->get_valid_moves(get_symbol());

    if (moves.empty())
        return std::nullopt;

    int bestScore = numeric_limits<int>::min();
    int alpha = numeric_limits<int>::min();
    int beta = numeric_limits<int>::max();

    optional<Move<char>> bestMove = nullopt;
    const int searchDepth = 3;

    for (const Move<char>& move : moves){
        FiveByFiveBoard simulatedBoard = *currentBoard;
        simulatedBoard.update_board(move);
        int score = minimax(simulatedBoard, searchDepth - 1, false, alpha, beta);

        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
        alpha = max(alpha, bestScore);
    }
    return bestMove;
}