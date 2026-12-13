#include "BoardGame_Framework.h"
#include "Obstacle_XO.h"
#include "Ultimate_XO.h"
#include "SUS_game.h"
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

void runSUSGame(){
    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUSBoard>();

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
        cout << "1. Obstacles Tic-Tac-Toe\n";
        cout << "2. Infinity Tic-Tac-Toe\n";
        cout << "3. Ultimate Tic-Tac-Toe\n";
        cout << "4. SUS Tic-Tac-Toe\n";
        cout << "5. Five-by-Five Tic-Tac-Toe\n";
        cout << "6. Word Tic-Tac-Toe\n";
        cout << "7. Misere Tic-Tac-Toe\n";
        cout << "8. Diamond Tic-Tac-Toe\n";
        cout << "9. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                runObstaclesGame();
                break;

            case 2:
                cout << "Infinity Tic-Tac-Toe is not implemented yet.\n";
                break;

            case 3:
                runUltimateGame();
                break;

            case 4:
                runSUSGame();
                break;

            case 5:
                runFiveByFiveGame();
                break;

            case 6:
                runWordGame();
                break;

            case 7:
                runMisere_game();
                break;
            
            case 8:
               runDiamondGame() ;
                break;

            case 9:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 9);

    return 0;
}
