#include "BoardGame_Framework.h"
#include "Obstacle_XO.h"
#include "Ultimate_XO.h"
#include "Five_By_Five.h"
#include "Word_Game.h"
#include "Misere.h"
#include "Diamond_Game.h"
#include <memory>
#include <iostream>

using namespace std;
using namespace bgf;

void runObstaclesGame(){
    auto ui = make_shared<ObstaclesUI>();
    auto board = make_shared<ObstacleBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);

    game.run();
}
void runUltimateGame(){
    auto ui = make_shared<UltimateConsoleUI>();
    auto board = make_shared<UltimateBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);

    game.run();
}

void runFiveByFiveGame(){
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto board = make_shared<FiveByFiveBoard>();
    
    auto players = ui->setup_players();
    
    GameEngine<char> game(board, players, ui);

    game.run();
}

void runWordGame() {

    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);

    game.run();
}

void runMisere_game(){
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);

    game.run();
}
void runDiamondGame() {
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);

    game.run();
}

int main()
{
    int choice;

    do
    {
        cout << "\n========== BOARD GAMES ==========\n";
        cout << "1. Numerical Tic-Tac-Toe\n";
        cout << "2. Obstacles Tic-Tac-Toe\n";
        cout << "3. Infinity Tic-Tac-Toe\n";
        cout << "4. Ultimate Tic-Tac-Toe\n";
        cout << "5. Memory Tic-Tac-Toe\n";
        cout << "6. Five-by-Five Tic-Tac-Toe\n";
        cout << "7. Word Tic-Tac-Toe\n";
        cout << "8. Misere Tic-Tac-Toe\n";
        cout << "9. Diamond Tic-Tac-Toe\n";
        cout << "10. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Numerical Tic-Tac-Toe is not implemented yet.\n";
                break;

            case 2:
                runObstaclesGame();
                break;

            case 3:
                cout << "Infinity Tic-Tac-Toe is not implemented yet.\n";
                break;

            case 4:
                runUltimateGame();
                break;

            case 5:
                cout << "Memory Tic-Tac-Toe is not implemented yet.\n";
                break;

            case 6:
                runFiveByFiveGame();
                break;

            case 7:
                runWordGame();
                break;

            case 8:
                runMisere_game();
                break;
            
            case 9:
               runDiamondGame() ;
                break;

            case 10:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 9);

    return 0;
}
