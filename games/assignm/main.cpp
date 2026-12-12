#include "BoardGame_Framework.h"
#include "memorygame.h"
#include "NumericalTTT.h"
#include"Pyramid TTT.h"
#include"InfinityTTT.h"
#include <memory>
#include <iostream>
#include <limits>

using namespace std;

void memorygame()
{
    auto board = std::make_shared<bgf::MemoryBoard>();
    auto ui = std::make_shared<bgf::MemoryConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_Numerical_Tic_Tac_Toe() {
    // create board and concule UI;
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalConsoleUI>();
    // ask for 2 player info.
    auto players = ui->setup_players();
    // create game engine and run.
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void FourByFour_Tic_Tac_Toe() {
    auto board = make_shared<FourByFourBoard>();
    auto ui = make_shared<FourByFourConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void PyramidTTT() {
    auto board = make_shared<PyramidBoard>();
    auto ui = make_shared<PyramidConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void InfinityTTT() {
    auto board = make_shared<InfinityBoard>();
    auto ui = make_shared<InfinityConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Memory X-O (3x3)\n"
            << "====================\n"
            << "2. Numerical_Tic_Tac_Toe (3x3)\n"
            << "====================\n"
            << "7. FourByFour Tic-Tac-Toe (3x5)\n"
            << "====================\n"
            << "8. Pyramid Tic-Tac-Toe (3x5)\n"
            << "====================\n"
            << "9. Infinity_Tic_Tac_Toe (3x3)\n"
            << "====================\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0)
        {
            break;
        }
        else if (choice == 1)
        {
            memorygame();
        }
        else if (choice == 2)
        {
            play_Numerical_Tic_Tac_Toe();
        }
        else if (choice == 8) {
            PyramidTTT();
        }
        else if (choice == 7) {
            FourByFour_Tic_Tac_Toe();
        }
        else if (choice == 9) {
            InfinityTTT();
        }
        else
        {
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        char play_again;
        std::cout << "\nDo you want to play another game? (y/n): ";
        std::cin >> play_again;

        if (play_again == 'n' || play_again == 'N')
        {
            break;
        }
        else if (play_again == 'y' || play_again == 'Y')
        {
            continue;
        }
        else
        {
            std::cout << "Invalid input, returning to main menu...\n";
        }
    }

   
}
