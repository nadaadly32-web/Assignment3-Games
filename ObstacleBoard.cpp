#include "ObstacleBoard.h"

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
