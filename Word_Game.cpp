#include "Word_Game.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <limits>

//These definitions allocate the shared static variables for the WordBoard class.
//They are defined outside the class to ensure that there is only one instance of each variable shared across all instances of the class. 
unordered_set<string> WordBoard::dictionary;
unordered_set<string> WordBoard::patterns;

// ==================== WordBoard ====================

WordBoard::WordBoard() : Board<char>(3, 3, BLANK){
    // Load the dictionary and generate patterns only once
    if (!dictionary.empty()) {
        return;
    }
    ifstream file("dic.txt");
    string word;
    while (file >> word){
        // Ignore words that are not exactly 3 letters
        if (word.length() != 3){
            continue;
        }
        dictionary.insert(word);

        // Generate all 8 possible patterns
        for (int mask = 0; mask < 8; mask++){
            string pattern = word;
            for (int i = 0; i < 3; i++){
                if (mask & (1 << i)){
                    pattern[i] = BLANK;
                }
            }
            patterns.insert(pattern);
        }
    }
    file.close();
}

bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y)){
        return false;
    }

    if (board[x][y] != BLANK){
        return false;
    }

    // Cast to unsigned char: isalpha() and toupper() have undefined behavior for negative values, which a signed char can hold (non-ASCII input).
    //isalpha() checks whether a character is an alphabetic letter
    if (!isalpha(static_cast<unsigned char>(letter))){
        return false;
    }

    board[x][y] = toupper(static_cast<unsigned char>(letter));
    n_moves++;
    return true;
}


// Returns true if the three cells form a dictionary word
bool WordBoard::is_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK){
        return false;
    }
    string word;
    word += a;
    word += b;
    word += c;
    return dictionary.find(word) != dictionary.end();
}

// Returns true if the three cells can form a dictionary word with the current letters and blanks
bool WordBoard::can_form_word(char a, char b, char c) const{
    string pattern;
    pattern += a;
    pattern += b;
    pattern += c;
    return patterns.count(pattern) > 0;
}

//counts how many of them could still become valid dictionary words.
int WordBoard::count_possible_words(int empty_cells) const {
    int count = 0;
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        //row
        char a = board[i][0];
        char b = board[i][1];
        char c = board[i][2];

        int blanks = (a == BLANK) + (b == BLANK) + (c == BLANK);

        if (blanks == empty_cells && can_form_word(a, b, c)) {
            count++;
        }

        // Column
        a = board[0][i];
        b = board[1][i];
        c = board[2][i];

        blanks = (a == BLANK) + (b == BLANK) + (c == BLANK);

        if (blanks == empty_cells && can_form_word(a, b, c)) {
            count++;
        }
    }

    // Main diagonal
    char a = board[0][0];
    char b = board[1][1];
    char c = board[2][2];

    int blanks = (a == BLANK) + (b == BLANK) + (c == BLANK);

    if (blanks == empty_cells && can_form_word(a, b, c)) {
        count++;
    }

    // Other diagonal
    a = board[0][2];
    b = board[1][1];
    c = board[2][0];

    blanks = (a == BLANK) + (b == BLANK) + (c == BLANK);

    if (blanks == empty_cells && can_form_word(a, b, c)) {
        count++;
    }

    return count;
}


bool WordBoard::is_win(const Player<char>& player) const{
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (is_word(board[i][0], board[i][1], board[i][2])){
            return true;
        }
        if (is_word(board[0][i], board[1][i], board[2][i])){
            return true;
        }
    }

    // Check main diagonal
    if (is_word(board[0][0], board[1][1], board[2][2])){
        return true;
    }

    // Check other diagonal
    if (is_word(board[0][2], board[1][1], board[2][0])){
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9;
}

std::unique_ptr<Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}


std::vector<Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            // Only generate moves for empty cells
            if (board[i][j] == BLANK){
                // Try every English letter
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    moves.push_back(Move<char>(i, j, letter));
                }
            }
        }
    }

    return moves;
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI() : ConsoleUI<char>() {}


array<shared_ptr<Player<char>>, 2> WordConsoleUI::setup_players(){
    // ========== Player 1 ==========

    PlayerType type1 = prompt_player_type("Player 1");
    shared_ptr<Player<char>> player1;

    if (type1 == PlayerType::HUMAN){
        string name1 = prompt_player_name("Player 1");
        player1 = make_shared<Player<char>>(name1, '1', PlayerType::HUMAN);
    }

    else if (type1 == PlayerType::RANDOM){
        player1 = make_shared<RandomPlayer<char>>("Random Computer 1", '1');
    }

    else if (type1 == PlayerType::AI){
        player1 = make_shared<WordMinimaxPlayer>("Smart AI 1", '1');
    }

    // ========== Player 2 ==========

    PlayerType type2 = prompt_player_type("Player 2");
    shared_ptr<Player<char>> player2;

    if (type2 == PlayerType::HUMAN){
        string name2 = prompt_player_name("Player 2");
        player2 = make_shared<Player<char>>(name2, '2', PlayerType::HUMAN);
    }

    else if (type2 == PlayerType::RANDOM){
        player2 = make_shared<RandomPlayer<char>>("Random Computer 2", '2');
    }

    else if (type2 == PlayerType::AI){
        player2 = make_shared<WordMinimaxPlayer>("Smart AI 2", '2');
    }

    return {player1, player2};
}



optional<Move<char>> WordConsoleUI::get_human_move(const Player<char>& player){
    int row, col;
    char letter;
    cout << "\n" << player.get_name() << "'s turn.\n";
    cout << "Enter row and column (0-2): ";
    while (!(cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    // Get a valid letter
    cout << "Enter a letter (A-Z): ";
    while (!(cin >> letter) || !isalpha(static_cast<unsigned char>(letter))){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a letter (A-Z): ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    letter = toupper(static_cast<unsigned char>(letter));
    return Move<char>(row, col, letter);
}

// ==================== WordMinimaxPlayer ====================

WordMinimaxPlayer::WordMinimaxPlayer(string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {}

char WordMinimaxPlayer::opponent_symbol() const{
    return (symbol == '1') ? '2' : '1';
}

int WordMinimaxPlayer::evaluate_board(const WordBoard& board, bool maximizing_turn) const{

    // Count possible words with one and two empty cells
    int one_empty = board.count_possible_words(1);
    int two_empty = board.count_possible_words(2);

    // Calculate the evaluation score
    int score = (one_empty * 10) + (two_empty * 2);

    // Positive score favors the AI, Negative score favors the opponent.
    if (maximizing_turn){
        return score;
    }
    return -score;
}

int WordMinimaxPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const{
    // 1. Stopping condition
    if (depth == 0){
        const WordBoard* word_board = dynamic_cast<const WordBoard*>(&sim_board);
        if (word_board == nullptr){
            return 0;
        }
        return evaluate_board(*word_board, is_maximizing);
    }

    // 2. Determine whose turn it is
    char current_symbol = is_maximizing ? get_symbol() : opponent_symbol();

    Player<char> current_player("Simulated Player", current_symbol, is_maximizing ? PlayerType::AI : PlayerType::HUMAN);

    // 3. Get all possible moves
    vector<Move<char>> moves = sim_board.get_valid_moves(current_symbol);

    if (moves.empty()){
        return 0;
    }

    // 4. AI's turn: maximize the score
    if (is_maximizing){
        int best_score = numeric_limits<int>::min();
        bool found_valid_move = false;
        for (const Move<char>& move : moves){
            // Clone the board
            auto simulated_board = sim_board.clone();

            // Apply the simulated move
            if (!simulated_board->update_board(move)){
                continue;
            }

            found_valid_move = true;
            int score;

            // Check whether the AI wins
            if (simulated_board->is_win(current_player)){
                //add depth to the score to prioritize winning sooner
                score = 1000 + depth;
            }

            // Check whether the game is a draw
            else if (simulated_board->is_draw(current_player)){
                score = 0;
            }

            // Continue searching
            else {
                score = minimax(*simulated_board, depth - 1, false, alpha, beta);
            }

            best_score = max(best_score, score);

            // Update alpha
            alpha = max(alpha, best_score);

            // Alpha-Beta pruning
            if (beta <= alpha){
                break;
            }
        }

        if (!found_valid_move){
            return 0;
        }

        return best_score;
    }

    // 5. Opponent's turn: minimize the score
    else{
        int best_score = numeric_limits<int>::max();
        bool found_valid_move = false;
        for (const Move<char>& move : moves){
            // Clone the board
            auto simulated_board = sim_board.clone();

            // Apply the simulated move
            if (!simulated_board->update_board(move)){
                continue;
            }

            found_valid_move = true;
            int score;

            // Check whether the opponent wins
            if (simulated_board->is_win(current_player)){
                // Subtract depth from the score to prioritize losing later
                score = -1000 - depth;
            }

            // Check whether the game is a draw
            else if (simulated_board->is_draw(current_player)){
                score = 0;
            }

            // Continue searching
            else{
                score = minimax(*simulated_board, depth - 1, true, alpha, beta);
            }

            best_score = min(best_score, score);

            // Update beta
            beta = min(beta, best_score);

            // Alpha-Beta pruning
            if (beta <= alpha){
                break;
            }
        }

        if (!found_valid_move){
            return 0;
        }

        return best_score;
    }
}

optional<Move<char>> WordMinimaxPlayer::choose_move(){
    // 1. Check whether the AI has a board
    if (boardPtr == nullptr){
        return nullopt;
    }

    // 2. Get all possible moves
    vector<Move<char>> moves = boardPtr->get_valid_moves(get_symbol());

    if (moves.empty()){
        return nullopt;
    }

    // 3. Initialize Minimax
    const int search_depth = 2;
    int best_score = numeric_limits<int>::min();
    int alpha = numeric_limits<int>::min();
    int beta = numeric_limits<int>::max();
    optional<Move<char>> best_move;

    // Player representing the AI
    Player<char> current_player(get_name(), get_symbol(), PlayerType::AI);

    // 4. Try every possible move
    for (const Move<char>& move : moves){
        // Clone the real board
        auto simulated_board = boardPtr->clone();

        // Apply the move to the cloned board
        if (!simulated_board->update_board(move)){
            continue;
        }

        int score;

        // 5. Check whether the AI wins immediately
        if (simulated_board->is_win(current_player)){
            score = 1000 + search_depth;
        }

        // Check whether the game is a draw
        else if (simulated_board->is_draw(current_player)){
            score = 0;
        }

        // 6. Continue searching using Minimax
        else{
            score = minimax(*simulated_board, search_depth - 1, false, alpha, beta);
        }

        // 7. Keep the move with the highest score
        if (score > best_score){
            best_score = score;
            best_move = move;
        }
        
        // Update alpha
        alpha = max(alpha, best_score);
    }

    // 8. Return the best move
    return best_move;
}