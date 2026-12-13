#include "MisereTicTacToe.h"

#include <iostream>
#include <limits>

// ==================== MisereXOBoard ====================

MisereXOBoard::MisereXOBoard()
    : bgf::Board<char>(3, 3, BLANK) { // Constructs a 3 x 3 board that is filled by blank ' ' by default.
}

bool MisereXOBoard::has_three_in_a_row(char s) const {
    for (int i = 0; i < 3; ++i) {       // this loop checks if there is a row or a column
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s); // if a matching row or column has not been found, it checks the diagonals and returns true if there are diagonals.
}

bool MisereXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();       // get the x-coordinate 
    int y = move.get_y();       // get the y-coordinate 
    char sym = move.get_symbol();   // get the symbol ('X' or 'O') 

    if (!in_bounds(x, y) || board[x][y] != BLANK) { // return false if our x and y coordinates are not in bounds (e.g. [4,1]) or if the target spot is not blank (occupied). In this case, GameEngine sees false and asks the user to enter a valid move.
        return false;
    }

    board[x][y] = sym;  // if its a valid move, assign the symbol to its target place in the board vector.
    ++n_moves;          // increase the number of current moves by 1 to keep track of how many moves have been made so far and then returns true.
    return true;
}

bool MisereXOBoard::is_win(const bgf::Player<char>& /*player*/) const {
    // In Misère Tic-Tac-Toe, making a move never directly causes you to win;
    // you only win when the opponent is forced into losing.
    return false;
}

bool MisereXOBoard::is_lose(const bgf::Player<char>& player) const {    // returns whether the player has lost (i.e., whether the player has made a three-in-a-row)
    return has_three_in_a_row(player.get_symbol());
}

bool MisereXOBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return n_moves == 9 && !has_three_in_a_row('X') && !has_three_in_a_row('O'); // the game is a draw if nine moves have been made so far (i.e., no more available moves for either player) AND neither player has won.
}

std::vector<bgf::Move<char>> MisereXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;     // make a vector called 'moves' of type Move to store the available moves
    moves.reserve(9 - n_moves);             // the number of available moves (i.e., the size of the vector) equals 9 - the number of moves made so far. This value is pre-allocated to the vector so no time is wasted resizing.

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) { // iterate on all cells on the board
            if (board[i][j] == BLANK) {     // if a cell is blank, add it to the vector of available moves by constructing the move inside the vector. (done for every cell)
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) { // pass 3 to the constructor because each cell in the console grid is 3 characters wide
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() { // return type is a pair of two smart pointers to 2 players.
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;  // array of pointers to players
    std::array<std::string, 2> labels = { "Player X", "Player O" }; 
    std::array<char, 2> symbols = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {       // i = 0 (for player X) then 1 (for player O)
        std::string name = prompt_player_name(labels[i]);       // get the name of the player using the prompt in board game framework
        bgf::PlayerType type = prompt_player_type(labels[i]);   // get the player type as well

        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is unavailable for Misere Tic-Tac-Toe. Please choose Human or Random Computer.\n";
            type = prompt_player_type(labels[i]);
        }

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]); // if the type is random, make this player a RANDOM bot
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);     // otherwise, make them a HUMAN
        }
    }

    return players;     // return the players array
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) { // takes the input from the user and returns it as a Move object
    int x, y;           // initialize coordinates
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2, e.g. 0 0 is the top-left corner) [Avoid 3-in-a-row!]: ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) { // std::cin >> x >> y returns 0 if the reading process failed and returns 1 otherwise.
        std::cin.clear();       // if the user typed 'abc', cin enters a broken state and 'abc\n' is waiting in the buffer. without cleaning it up, the loop runs indefinitely without ever waiting for the user again. this line prevents this.
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ignore the bad input stuck in the buffer
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: "; // allows the user to re-input by evaluating the std::cin in the while condition
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


//int main() {
//    auto ui = std::make_shared<MisereConsoleUI>();
//    auto players = ui->setup_players();
//    auto board = std::make_shared<MisereXOBoard>();
//    bgf::GameEngine<char> engine(board, players, ui);
//    engine.run();
//}