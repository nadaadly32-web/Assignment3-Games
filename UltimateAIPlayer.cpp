

int UltimateAIPlayer::evaluate(const Board<char>& board) const{
    // STEP 1: Create temporary players.
    Player<char> ai("AI", this->symbol, PlayerType::AI);
    Player<char> opponent("Opponent", opponent_symbol(), PlayerType::AI);

    // STEP 2: Check whether the entire game has ended.
    // Terminal state evaluation
    if (board.is_win(ai))
        return 100000;

    if (board.is_win(opponent))
        return -100000;

    if (board.is_draw(ai))
        return 0;

    // STEP 3: Access UltimateBoard-specific functions.
    //downcasting the base class must be polymorphic
    const UltimateBoard* ultimateBoard = dynamic_cast<const UltimateBoard*>(&board);

    if (ultimateBoard == nullptr)
        return 0;

    char aiSymbol = this->symbol;
    char oppSymbol = opponent_symbol();

    int score = 0;

    // STEP 4: Assign importance to positions on the large board.
    const int boardWeight[3][3] = {
        {3, 2, 3},
        {2, 4, 2},
        {3, 2, 3}
    };

    // STEP 5: Store the eight possible winning lines.
    const int lines[8][3][2] = {
        {{0,0}, {0,1}, {0,2}}, // row 0
        {{1,0}, {1,1}, {1,2}}, // row 1
        {{2,0}, {2,1}, {2,2}}, // row 2
        {{0,0}, {1,0}, {2,0}}, // col 0
        {{0,1}, {1,1}, {2,1}}, // col 1
        {{0,2}, {1,2}, {2,2}}, // col 2
        {{0,0}, {1,1}, {2,2}}, // diagonal "\"
        {{0,2}, {1,1}, {2,0}}  // diagonal "/"
    };
    
    // STEP 6: Evaluate the large board.
    for (int i = 0; i < 8; i++){ // 8 winning lines
        int aiCount = 0;
        int oppCount = 0;
        int emptyCount = 0;

        for (int j = 0; j < 3; j++){
            int r = lines[i][j][0];
            int c = lines[i][j][1];
            //It might return: 'X': X won, 'O': O won, D': draw, ' ': still active.
            char status =ultimateBoard->get_small_board_status(r, c);

            if (status == aiSymbol)
                aiCount++;

            else if (status == oppSymbol)
                oppCount++;

            else if (status == ' ')
                emptyCount++;
        }

        //we use += and -=: Because we want to accumulate scores from all eight lines, not replace the previous score.
        score += evaluateLine(aiCount, emptyCount, 200, 20);
        score -= evaluateLine(oppCount, emptyCount, 200, 20);
    }

    // STEP 7: Evaluate all nine small boards.
    for (int boardRow = 0; boardRow < 3; boardRow++){
        for (int boardCol = 0; boardCol < 3; boardCol++){
            char status = ultimateBoard->get_small_board_status(boardRow, boardCol);

            // If the small board is already won or drawn, we don't need to evaluate its lines.
            // AI won this small board.
            if (status == aiSymbol){
                score += 250 * boardWeight[boardRow][boardCol];
                continue;
            }

            // Opponent won this small board.
            if (status == oppSymbol){
                score -= 250 * boardWeight[boardRow][boardCol];
                continue;
            }

            // A drawn board cannot be won by either player.
            if (status == 'D')
                continue;

            // STEP 8: if the board is unfinished, evaluate the eight lines inside this small board.
            for (int i = 0; i < 8; i++){
                int aiCount = 0;
                int oppCount = 0;
                int emptyCount = 0;

                for (int j = 0; j < 3; j++){
                    int cellRow = lines[i][j][0];
                    int cellCol = lines[i][j][1];
                    char cell = ultimateBoard->get_small_cell(boardRow, boardCol, cellRow, cellCol);

                    if (cell == aiSymbol)
                        aiCount++;

                    else if (cell == oppSymbol)
                        oppCount++;

                    else if (cell == ' ')
                        emptyCount++;
                }

                score += evaluateLine(aiCount, emptyCount, 30, 5);
                score -= evaluateLine(oppCount, emptyCount, 30, 5);
            }
        }
    }
    // STEP 9: Return the final evaluation.
    return score;
}

int UltimateAIPlayer::minimax(Board<char>& board, int depth, bool is_maximizing, int alpha, int beta) const{
    // STEP 1: Create temporary players.
    Player<char> ai("AI", this->symbol, PlayerType::AI);
    Player<char> opponent("Opponent", opponent_symbol(), PlayerType::AI);

    // STEP 2: Check whether the game has ended (terminal conditions).
    //adding or subtracting depth from the score encourages the AI to win sooner and delay losing as long as possible.
    if (board.is_win(ai))
        return 100000 - depth;

    if (board.is_win(opponent))
        return -100000 + depth;

    if (board.is_draw(ai))
        return 0;

    // STEP 3: Stop searching when we reach the depth limit.
    if (depth >= MAX_DEPTH)
        return evaluate(board);

    // STEP 4: Get the legal moves for the current player.
    //is_maximizing is a boolean variable 
    char currentSymbol = is_maximizing ? this->symbol : opponent_symbol();
    vector<Move<char>> moves = board.get_valid_moves(currentSymbol);

    // No available moves.
    if (moves.empty())
        return evaluate(board);

    // STEP 5: MAXIMIZING TURN (AI).
    if (is_maximizing){
        //This initializes bestScore to the smallest possible int value.
        int bestScore = numeric_limits<int>::lowest();
        bool exploredMove = false;

        for (const Move<char>& move : moves){
            // Try this move on the simulation board.
            if (!board.update_board(move))
                continue;

            exploredMove = true;
            // Now it is the opponent's turn (recursive step).
            int score = minimax(board, depth + 1, false, alpha, beta);

            // Restore the board to its previous state (backtracking).
            board.undo_move(move);

            // Keep the highest score.
            bestScore = max(bestScore, score);

            // Update alpha.
            //Alpha represents the best score MAX (the AI) can guarantee so far.
            alpha = max(alpha, bestScore);

            // Alpha-beta pruning.
            // AI will not consider moves that are worse than the best option already found for the opponent.
            if (beta <= alpha)
                break;
        }

        //This is a safety check that prevents Minimax from returning an untouched extreme value when it couldn't explore any moves.
        //Minimax evaluates the current board and returns its score.
        if (!exploredMove)
            return evaluate(board);
        return bestScore;
    }

    // STEP 6: MINIMIZING TURN (OPPONENT).
    else{
        int bestScore = numeric_limits<int>::max();
        bool exploredMove = false;

        for (const Move<char>& move : moves){
            // Try this move on the simulation board.
            if (!board.update_board(move))
                continue;

            exploredMove = true;

            // Now it is the AI's turn.
            int score = minimax(board, depth + 1, true, alpha, beta);

            // Restore the board to its previous state.
            board.undo_move(move);

            // Keep the lowest score.
            bestScore = min(bestScore, score);

            // Update beta.
            beta = min(beta, bestScore);

            // Alpha-beta pruning.
            if (beta <= alpha)
                break;
        }
        if (!exploredMove)
            return evaluate(board);
        return bestScore;
    }
}
