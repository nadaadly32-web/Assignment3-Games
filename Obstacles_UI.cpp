#include "Obstacles_UI.h"
#include <iostream>

using namespace std;
using namespace bgf;

ObstaclesUI::ObstaclesUI() : ConsoleUI<char>(2)
{
}

PlayerType ObstaclesUI::choose_type(const string& label)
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

array<shared_ptr<Player<char>>, 2> ObstaclesUI::setup_players()
{
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = choose_type("Player 1");

    string name2 = prompt_player_name("Player 2");
    PlayerType type2 = choose_type("Player 2");

    shared_ptr<Player<char>> player1;
    shared_ptr<Player<char>> player2;

    if (type1 == PlayerType::RANDOM)
        player1 = make_shared<RandomPlayer<char>>(name1, 'X');
    else
        player1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);

    if (type2 == PlayerType::RANDOM)
        player2 = make_shared<RandomPlayer<char>>(name2, 'O');
    else
        player2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);

    return {player1, player2};
}

optional<Move<char>> ObstaclesUI::get_human_move(const Player<char>& player)
{
    int x, y;

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0-5): ";

    cin >> x >> y;

    return Move<char>(x, y, player.get_symbol());
}