#include "ObstacleBoard.h"
#include <vector>
#include <utility>
#include <cstdlib>   
#include <ctime>     
#include <random>
using namespace std;

ObstacleBoard::ObstacleBoard(): Board<char>(SIZE, SIZE, EMPTY) {
    srand(time(0));
}

void ObstacleBoard::addObstacles(int count) {
    vector<pair<int, int>> emptyCells;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == EMPTY) {
                emptyCells.push_back({i, j});
            }
        }
    }

    for (int k = 0; k < count && !emptyCells.empty(); k++) {
        int index = rand() % emptyCells.size();

        int r = emptyCells[index].first;
        int c = emptyCells[index].second;

        board[r][c] = OBSTACLE;

        emptyCells.erase(emptyCells.begin() + index);
    }
}

int ObstacleBoard::countDirection(int row, int col, int dr, int dc, char symbol) const {
    int count = 1;

    while (in_bounds(row + dr, col + dc) && board[row + dr][col + dc] == symbol) {
        count++;
        row += dr;
        col += dc;
    }
    return count;
}

bool ObstacleBoard::checkFourFrom(int row, int col, char symbol) const
{
    int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    for (int i = 0; i < 4; i++){
        int dr = directions[i][0];
        int dc = directions[i][1];
        int total = 1;

        total += countDirection(row, col, dr, dc, symbol);
        total += countDirection(row, col, -dr, -dc, symbol);

        if (total - 1 >= 4)
            return true;
    }
    return false;
}

bool ObstacleBoard::isBoardFull() const
{
    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            if (board[i][j] == EMPTY)
                return false;
        }
    }
    return true;
}

bool ObstacleBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) return false;        
    if (board[x][y] != EMPTY) return false;    

    board[x][y] = symbol;
    n_moves++;
    movesThisRound++;

    if (movesThisRound == 2) {                 
        addObstacles(2);
        movesThisRound = 0;
    }
    return true;
}

bool ObstacleBoard::is_win(const Player<char>& player) const {
    char symbol = player.get_symbol();

    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            if (board[i][j] == symbol && checkFourFrom(i, j, symbol)){
                return true;
            }
        }
    }
    return false;
}

bool ObstacleBoard::is_draw(const Player<char>& player) const
{
    return isBoardFull() && !is_win(player);
}

vector<Move<char>> ObstacleBoard::get_valid_moves(char symbol) const{
    vector<Move<char>> moves;
     for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            if (board[i][j] == EMPTY)
                moves.push_back(Move<char>(i, j, symbol));
    return moves;
}

unique_ptr<Board<char>> ObstacleBoard::clone() const{ 
    return make_unique<ObstacleBoard>(*this);
}