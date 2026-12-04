#include "NumericalTTT.h"
#include<memory>
#include<iostream>
#include<limits>
using namespace std;
void play_Numerical_Tic_Tac_Toe(){
	// create board and concule UI;
	auto board = make_shared<NumericalBoard>();
	auto ui = make_shared<NumericalConsoleUI>();
	// ask for 2 player info.
	auto players = ui->setup_players();
	// create game engine and run.
	bgf::GameEngine<int> game(board, players, ui);
	game.run();
}
	int main() {
            while (true) {
                    cout 
                    << "\n============================\n"
                    << "   FCAI Board Games Menu\n"
                    << "==============================\n"
                    << "1. Numerical_Tic_Tac_Toe (3x3)\n"
                    << "0. Exit\n"
                    << "Choose a game: ";

                int choice;
                if (!(cin >> choice)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    continue;
                }

                if (choice == 0) break;

                switch (choice) {
                case 1:
                    play_Numerical_Tic_Tac_Toe();
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
                    break;
                }
            }
            cout << "ya rab A+\n";
            return 0;
}