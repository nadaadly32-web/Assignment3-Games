#include "SUS_game.h"
#include <iostream>
#include <limits>
using namespace std;
using namespace bgf;

//          ========== SUSboard ==========
SUSBoard::SUSBoard(): Board<char>(3, 3, BLANK){
    scoreS = 0;
    scoreU = 0;
}

int SUSBoard::countSUSAt(int x, int y) const {
    int count = 0;
    // Check horizontal
    if (board[x][0] == 'S' &&
        board[x][1] == 'U' &&
        board[x][2] == 'S') {
        count++;
    }
    // Check vertical
    if (board[0][y] == 'S' &&
        board[1][y] == 'U' &&
        board[2][y] == 'S') {
        count++;
    }
    // Check main diagonal
    if (x == y &&
        board[0][0] == 'S' &&
        board[1][1] == 'U' &&
        board[2][2] == 'S') {
        count++;
    }
    // Check other diagonal
    if (x + y == 2 &&
        board[0][2] == 'S' &&
        board[1][1] == 'U' &&
        board[2][0] == 'S') {
        count++;
    }
    return count;
}

int SUSBoard::get_score(char symbol) const {
    if (symbol == 'S') {
        return scoreS;
    }
    else {
        return scoreU;
    }
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    if (symbol != 'S' && symbol != 'U') {
        return false;
    }

    board[x][y] = symbol;
    n_moves++; //from the framework board

    int count = countSUSAt(x, y);

    if (symbol == 'S') {
        scoreS += count;
    }
    else {
        scoreU += count;
    }

    return true;
}

bool SUSBoard::undo_move(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != symbol) {
        return false;
    }

    int count = countSUSAt(x, y);

    if (symbol == 'S') {
        scoreS -= count;
    }
    else {
        scoreU -= count;
    }

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {

    if (n_moves != 9) {
        return false;
    }

    char symbol = player.get_symbol(); 

    if (symbol == 'S') {
        return scoreS > scoreU;
    }
    else {
        return scoreU > scoreS;
    }
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves != 9) {
        return false;
    }

    return get_score(player.get_symbol()) <
           get_score(player.get_symbol() == 'S' ? 'U' : 'S');
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    if (n_moves == 9 && scoreS == scoreU) {
        return true;
    }
    return false;
}

unique_ptr<Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

//          ========== SUSMinimaxPlayer ==========
SUSMinimaxPlayer::SUSMinimaxPlayer(string name, char symbol)
                : Player<char>(name, symbol, PlayerType::AI){
    if (symbol == 'S') {
        opponent_symbol = 'U';
    }
    else {
        opponent_symbol = 'S';
    }
}

int SUSMinimaxPlayer::minimax(SUSBoard& board, bool isMaximizing) {

    if (board.get_valid_moves(this->symbol).empty()) {
        return board.get_score(this->symbol)- board.get_score(opponent_symbol);
    }

    if (isMaximizing) { //ai trying to get the highest difference
        int bestScore = numeric_limits<int>::min();
        vector<Move<char>> moves = board.get_valid_moves(this->symbol);

        for (int i = 0; i < moves.size(); i++) {
            board.update_board(moves[i]);

            int score = minimax(board, false);

            board.undo_move(moves[i]);

            if (score > bestScore) {
                bestScore = score;
            }
        }

        return bestScore;
    }

    else { //opponent trying to get smallest difference
        int bestScore = numeric_limits<int>::max();

        vector<Move<char>> moves = board.get_valid_moves(opponent_symbol);

        for (int i = 0; i < moves.size(); i++) {
            board.update_board(moves[i]);

            int score = minimax(board, true);

            board.undo_move(moves[i]);

            if (score < bestScore) {
                bestScore = score;
            }
        }
        return bestScore;
    }
}

optional<Move<char>> SUSMinimaxPlayer::choose_move() {

    const SUSBoard* currentBoard = dynamic_cast<const SUSBoard*>(boardPtr);

    if (currentBoard == nullptr) {
        return nullopt;
    }

    SUSBoard board = *currentBoard;

    vector<Move<char>> moves = board.get_valid_moves(this->symbol);

    if (moves.empty()) {
        return nullopt;
    }

    int bestScore = numeric_limits<int>::min();
    Move<char> bestMove = moves[0];

    for (int i = 0; i < moves.size(); i++) {

        board.update_board(moves[i]);

        int score = minimax(board, false);

        board.undo_move(moves[i]);

        if (score > bestScore) {
            bestScore = score;
            bestMove = moves[i];
        }
    }

    return bestMove;
}

//          ========== SUSConsoleUI ==========
SUSConsoleUI::SUSConsoleUI(): ConsoleUI<char>(3) {

}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {

    array<shared_ptr<Player<char>>, 2> players;

    PlayerType type1 = prompt_player_type("Player S");

    if (type1 == PlayerType::HUMAN) {
        string name = prompt_player_name("Player S");
        players[0] = make_shared<Player<char>>(name, 'S', PlayerType::HUMAN);
    }
    else if (type1 == PlayerType::RANDOM) {
        players[0] = make_shared<RandomPlayer<char>>("Random Computer", 'S');
    }
    else {
        players[0] = make_shared<SUSMinimaxPlayer>("Smart AI", 'S');
    }

    PlayerType type2 = prompt_player_type("Player U");

    if (type2 == PlayerType::HUMAN) {
        string name = prompt_player_name("Player U");
        players[1] = make_shared<Player<char>>(name, 'U', PlayerType::HUMAN);
    }
    else if (type2 == PlayerType::RANDOM) {
        players[1] = make_shared<RandomPlayer<char>>("Random Computer", 'U');
    }
    else {
        players[1] = make_shared<SUSMinimaxPlayer>("Smart AI", 'U');
    }

    return players;
}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol()
         << "), enter row and column [0 to 2]: ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return Move<char>(x, y, player.get_symbol());
}