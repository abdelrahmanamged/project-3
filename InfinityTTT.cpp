#include"InfinityTTT.h"
#include<iostream>
#include <limits>
#include <set>
using namespace std;
InfinityBoard::InfinityBoard() :bgf::Board<char>(3, 3, BLANK) {

}
bool InfinityBoard::is_valid_line(char a, char b, char c, char symbol)const {
	return a == symbol && b == symbol && c == symbol;
}
bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    history.push_back({ x,y });
    if (n_moves > 6) {
        board[history.front().first][history.front().second] = BLANK;
        history.pop_front();
    }
    return true;
}
bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}
bool InfinityBoard::is_draw(const bgf::Player<char>& player) const
{
     return false; // game never ends in draw it continues until someone wins.
}
vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {//loop over every row
        for (int j = 0; j < columns; j++)// loop over every column
        {
            if (board[i][j] == BLANK)//only empty cell can receive a move.
            {
                    moves.emplace_back(i, j, symbol);//add move(row i,column j ,symbol) to list.
            }
        }
    }
    return moves;
}
InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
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

optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
        << "Enter  row and column (0-2): ";

    int x,y;

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row and column between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}