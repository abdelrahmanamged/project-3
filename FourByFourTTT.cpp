#include"FourByFourTTT.h"
#include<iostream>
#include <limits>
#include <set>
using namespace std;
FourByFourBoard::FourByFourBoard() :bgf::Board<char>(4, 4, BLANK) {
	board[0][0] = 'O';
	board[0][1] = 'X';
	board[0][2] = 'O';
	board[0][3] = 'X';
	board[3][0] = 'X';
	board[3][1] = 'O';
	board[3][2] = 'X';
	board[3][3] = 'O';

}
bool FourByFourBoard::is_valid_line(char a, char b, char c, char symbol)const {
	return a == symbol && b == symbol && c == symbol;
}
bool FourByFourBoard::is_win(const bgf::Player<char>& player) const
{
	char s = player.get_symbol();
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 2; j++)
		{
			if (is_valid_line(board[i][j], board[i][j+1], board[i][j+2],s) // check row
				|| is_valid_line(board[j][i], board[j+1][i], board[j+2][i],s)) // check column
			{
				return true;
			}
		}
		
	}
	for (int i = 0; i < 2; i++) // for diagonals
	{
		for (int j = 0; j < 2; j++)
		{
			if (is_valid_line(board[i][j], board[i + 1][j + 1], board[i + 2][j + 2], s) 
				|| is_valid_line(board[i][j+2], board[i + 1][j+1], board[i + 2][j], s))
			{
				return true;
			}
		}

	}
	return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const
{
	if (is_win(player)) {
		return false;
	}
	char opponent;
	if (player.get_symbol()=='X')
	{
		opponent = 'O';//if player 1 is x then player 2 is o
	}
	else {
		opponent = 'X';
	}
	if (get_valid_moves(opponent).empty()) { // all moves of second player if vector is empty so is draw
		return true;
	}
	return false;
}
vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
	vector<bgf::Move<char>> moves;
	int dx[4] = { -1, 1, 0, 0 };  
	int dy[4] = { 0, 0, -1, 1 };    
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < columns; j++) {
			if (board[i][j] == symbol) {
				for (int d = 0; d < 4; d++) {
					int new_x = i + dx[d];
					int new_y = j + dy[d];
					if (in_bounds(new_x, new_y) && board[new_x][new_y] == BLANK) {
							moves.emplace_back(new_x, new_y, symbol, i, j);
						}
					}
				}
			}
		}
		return moves;
}
bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char s = move.get_symbol();
	if (!move.has_origin()) {
		return false;
	}
	int from_x = move.get_origin()->first;
	int from_y = move.get_origin()->second;
	if (!in_bounds(x, y) || !in_bounds(from_x, from_y)) {
		return false;
	}
	if (board[from_x][from_y] != s) { // board [][] is empty or has  symbol of other player.
		return false;
	}
	if (board[x][y] != BLANK) { // board[][] has symbol so reject it .
		return false;
	}
	if (abs(x - from_x) + abs(y - from_y) != 1) { //this prevent jump over board
		return false;
	}
	board[from_x][from_y] = BLANK;
	board[x][y] = s;
	++n_moves;
	return true;
}


FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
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

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
	cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
		<< ", enter the token to move and where to put it.\n"
		<< "Enter from row, from column, to row, to column (0-3): ";

	int from_x, from_y, to_x, to_y;

	while (!(cin >> from_x >> from_y >> to_x >> to_y)
		|| from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3
		|| to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Enter four numbers between 0 and 3: ";
	}

	return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}