#include"Pyramid TTT.h"
#include<iostream>
#include <limits>
#include <set>
using namespace std;

PyramidBoard::PyramidBoard() :bgf::Board<char>(3, 5, BLANK) {
	board[0][0] = '#'; board[0][1] = '#'; board[0][3] = '#'; board[0][4] = '#';
	board[1][0] = '#'; board[1][4] = '#';
}
bool PyramidBoard::is_valid_line(char a, char b, char c, char symbol)const {
	return a == symbol && b == symbol && c == symbol;
}
bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = s;
    ++n_moves;
    return true;
}
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    if (is_valid_line(board[1][1],board[1][2],board[1][3],s)
        || is_valid_line(board[2][0], board[2][1], board[2][2],s)
        || is_valid_line(board[2][2], board[2][3], board[2][4],s)
        || is_valid_line(board[0][2], board[1][2], board[2][2],s)
        || is_valid_line(board[2][1], board[2][2], board[2][3], s))
    {
        return true;
    }
       return is_valid_line(board[0][2], board[1][1], board[2][0],s) || is_valid_line(board[0][2], board[1][3], board[2][4],s);
    
}
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9)
    {
        return false; // board is still has empty spaces.
    }
    if (is_win(player)) {
        return false;// if winner player is exist so no draw. 
    }
    return true; // write draw means board is full and nobody win.
}
vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {//loop over every row
        for (int j = 0; j < columns; j++)// loop over every column
        {
            if (board[i][j] == BLANK)//only emoty cell can receive a move.
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
PyramidConsoleUI::PyramidConsoleUI() :bgf::ConsoleUI<char>(3) {
}
array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        switch (type) {
            case bgf::PlayerType::AI:
                cout << "smart AI is not available in this game . using random computer instead.\n";
            case bgf::PlayerType::RANDOM:
                return make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
    };

        return {
            create_player("Player X", 'X'),
            create_player("Player O", 'O')
        };
}
    optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
        cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
            << "Enter from row(0-2) and column(0-4): ";
        int x, y;
        while (!(cin >> x >> y ) ||x < 0 || x > 2 || y < 0 ||y > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter  row(0-2) and column(0-4) : ";
        }

        return bgf::Move<char>(x,y, player.get_symbol());
    }
