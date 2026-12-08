#include "UltimateUI.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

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