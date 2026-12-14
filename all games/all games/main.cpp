#include "BoardGame_Framework.h"
#include "memorygame.h"
#include "NumericalTTT.h"
#include "Pyramid TTT.h"
#include "InfinityTTT.h"
#include "FourByFourTTT.h"
#include "fourinrow.h"
#include <memory>
#include "TIC_TAC_TOW_5x5.h"
#include "word_tic_tac_tow.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <memory>
#include "sus.h"
using namespace std;

// ============================================================================
// Group Task Games
// ============================================================================

void memorygame()
{
    auto board = std::make_shared<bgf::MemoryBoard>();
    auto ui = std::make_shared<bgf::MemoryConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_Numerical_Tic_Tac_Toe()
{
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void InfinityTTT()
{
    auto board = make_shared<InfinityBoard>();
    auto ui = make_shared<InfinityConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ============================================================================
//  Omar Ayman Mohamed
// ============================================================================

void play_5x5_Tic_Tac_Toe()
{
    auto board = std::make_shared<TIC_TAC_TOW_5x5>();
    auto ui = std::make_shared<TIC_TAC_TOW_5x5_UI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_Word_Tic_Tac_Toe()
{
    auto board = std::make_shared<WordTicTacToeBoard>("dic.txt");
    auto ui = std::make_shared<WordTicTacToeUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

// ============================================================================
// Yassine Awadallah Bakry
// ============================================================================

void FourByFour_Tic_Tac_Toe()
{
    auto board = make_shared<FourByFourBoard>();
    auto ui = make_shared<FourByFourConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void PyramidTTT()
{
    auto board = make_shared<PyramidBoard>();
    auto ui = make_shared<PyramidConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// ============================================================================
//  Hesham Waleed Fawzi
// ============================================================================
void run_MisereTicTacToe()
{
    auto ui = std::make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<MisereXOBoard>();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void run_DiamondTicTacToe()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<DiamondXOBoard>();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
//============================================================================
// Abdelrahman Amged Mosad
//============================================================================
void fourinrow()
{
    auto ui = std::make_shared<bgf::fourConsoleUI>();
    auto board = std::make_shared<bgf::fourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
};

void sus()
{
    auto board = std::make_shared<bgf::susBoard>();
    auto ui = std::make_shared<bgf::susConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

// ============================================================================
// Main Menu
// ============================================================================

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    while (true)
    {
        std::cout << "\n==================================================\n"
                  << "              Board Games Menu               \n"
                  << "==================================================\n"
                  << "--- Group Task Games ---\n"
                  << "1. Memory X-O (3x3)\n"
                  << "2. Numerical Tic-Tac-Toe (3x3)\n"
                  << "3. Infinity Tic-Tac-Toe (3x3)\n"
                  << "\n---  Abdelrahman Amgad  ---\n"
                  << "4. SUS (3x3) \n"
                  << "5. Four-in-a-row (6x7) \n"
                  << "\n---  Omar Ayman  ---\n"
                  << "6. 5x5 Tic-Tac-Toe (5x5)\n"
                  << "7. Word Tic-Tac-Toe (3x3)\n"
                  << "\n---  Hesham Waleed  ---\n"
                  << "8. Misere Tic-Tac-Toe (3x3) \n"
                  << "9. Diamond Tic-Tac-Toe (5x5) \n"
                  << "\n---  Yassine Awadallah  ---\n"
                  << "10. 4x4 Tic-Tac-Toe (4x4)\n"
                  << "11. Pyramid Tic-Tac-Toe (3x5)\n"
                  << "==================================================\n"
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
        else if (choice == 3)
        {
            InfinityTTT();
        }
        else if (choice == 4)
        {
            fourinrow();
        }
        else if (choice == 5)
        {
            sus();
        }
        else if (choice == 6)
        {
            play_5x5_Tic_Tac_Toe();
        }
        else if (choice == 7)
        {
            play_Word_Tic_Tac_Toe();
        }
        else if (choice == 8)
        {
            run_MisereTicTacToe();
        }
        else if (choice == 9)
        {
            run_DiamondTicTacToe();
        }
        else if (choice == 10)
        {
            FourByFour_Tic_Tac_Toe();
        }
        else if (choice == 11)
        {
            PyramidTTT();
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

    return 0;
}