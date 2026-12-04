#include "NumericalTTT.h"
#include<iostream>
#include <limits>
#include <set>
using namespace std;

//=========================NumericalBoard=========================//

NumericalBoard::NumericalBoard()
	: bgf::Board<int>(3, 3, EMPTY), //calls base class constructor with 3 rows ,3 columns  and EMPTY(0) as blank value.
	odd_numbers{ 1,3,5,7,9 },// numbers avalible for player 1
	even_numbers{ 2,4,6,8 } {// numbers avalible for player 2
}

bool NumericalBoard::is_valid_line(int a, int b, int c) const {//only read value and never modified board.
	return a != EMPTY && b != EMPTY && c != EMPTY && (a + b + c == 15); // for win non of cell is empty and sum of a,b,c in 3 columns or 3 rows or 2 diagonal is equal 15.
}
// validates move and applies it to board ,return false if it is rejected.
bool NumericalBoard::update_board(const bgf::Move<int>& move) { 
	int x = move.get_x();// row chosen by player.
	int y = move.get_y();// column chosen by player.
	int num = move.get_symbol();// number to place(moves symbol hold numbers in this game).
	// rejected if cell is out of bounds or already occupied
	// inbounds is checked first so board[x][y] is never read with bad index.
	if (!in_bounds(x,y) || board[x][y] != EMPTY)
	{
		return false;//invalid move:nothing is change.
	}
	set<int>* avalible = nullptr; // not iterate to anything till now.
		if (n_moves % 2 == 0)// n moves start with 0.
		{
			avalible = &odd_numbers; // player 1 will play if n-moves = even mumber he will play with his odd numbers.
		}
		else {
			avalible = &even_numbers;// player 2 will play if n-moves = odd mumber he will play with his even numbers.
		}
	// search for chosen number in the current player set of unused numbers.
	set<int>::iterator it = avalible->find(num);
	// if it is not found number is either wrong type (odd/even) or already used.
	if (it == avalible->end()) {
		return false; // regected move nothing has been change.
	}
	// all checks passed: remove number from set so can not use it again.
	avalible->erase(it); // remove number from set, store it in cell, increment n moves.
	board[x][y] = num;// place number in chosen cell.
	n_moves++;//count moves(this also switches turn to other player).
	return true;// move is applied sucessfully.
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
	(void)player; // win codition not depend on who is playing but on the last player who satisfy condition (a+b+c=15).
	for (int i = 0; i < 3; i++)
	{
		if (is_valid_line(board[i][0],board[i][1],board[i][2]) // check for row
			|| is_valid_line(board[0][i], board[1][i], board[2][i])) // check for column
		{
			return true;
		}
	}
	return is_valid_line(board[0][0], board[1][1], board[2][2]) // diagonal from upper left to lower right.
		|| is_valid_line(board[0][2], board[1][1], board[2][0]);// diagonal from upper right to lower left.
		
}
// check if game ended in draw : board is full and nobody won.
bool NumericalBoard::is_draw(const bgf::Player<int>& player)const {
	if (n_moves < 9)
	{
		return false; // board is still has empty spaces.
	}
	if (is_win(player)) {
		return false;// if winner player is exist so no draw. 
	}
	return true; // write draw means board is full and nobody win.
}
// generates every legel moves (empty cell+unused numbers) for given player.
vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
	vector<bgf::Move<int>> moves;// will hold all possible moves
	set<int> avalible;// copy of numbers that this player can still used.
	if (symbol == 1) {
		avalible = odd_numbers; // player 1 odd numbers {1,3,5,7,9}
	}
	else {
		avalible = even_numbers;// player 2 even numbers{2,4,6,8}
	}
	for (int i = 0; i < rows; i++){//loop over every row
		for (int j = 0; j < columns; j++)// loop over every column
		{
			if (board[i][j] == EMPTY)//only emoty cell can receive a move.
			{
				for (int num : avalible) {// try every number player sstill has.
					moves.emplace_back(i, j, num);//add move(row i,column j ,number num) to list.
				}
			}
		}
	}
	return moves; // return all legel moves.
}

//=========================NumericalConsoleUI=========================//

// calls base concule ui constructor with cell width 3.
NumericalConsoleUI::NumericalConsoleUI() :bgf::ConsoleUI<int>(3) {
}
// ask for both players info and creates them (player 1 =odd , 2=even)
array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
	//locale lambda that creates ONE player so code not repeated for each player.
	// // this let it call the UI S prompt functions.
	auto create_player = [this](const string& label, int symbol) -> shared_ptr<bgf::Player<int>> {
		string name = prompt_player_name(label);// read player name from users
		bgf::PlayerType type = prompt_player_type(label);// read players type (human / random / AI)

		switch (type) {
		case bgf::PlayerType::AI:// smart is not implemented in this game
			cout << "smart AI is not available in this game . using random computer instead.\n";
		case bgf::PlayerType::RANDOM:
			return make_shared<bgf::RandomPlayer<int>>(name, symbol);
		case bgf::PlayerType::HUMAN:// also used as default for any other values.
		default:
			return make_shared<bgf::Player<int>>(name, symbol,bgf::PlayerType::HUMAN);
		}
		};
	// create both players symbol 1 = player 1 (odd) & symbol 2 = player 2 (even)
	// symbols 1&2 are what get_valid_moves() uses to pick number set.
	return{
		create_player("Player 1 (Odd)",1),
		create_player("Player 2 (Even)",2)
	};
}
// ask Human player for a move(row, column,number) and return it.
optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
	//show numbers this player can still use (taken from valid moves)
	set<int> avalible;
	// get board from player skip this block  if ptr is null.
	if (const bgf::Board<int>* b = player.get_board_ptr()) {
		// loop over every legel move this player has.
		for (const auto& m : b->get_valid_moves(player.get_symbol())) {
			avalible.insert(m.get_symbol());// keep only number of each moves.
		}
	}
	// show players name and numbers can they still use.
	cout << "\n" << player.get_name() << ", available numbers: ";
	for (int n : avalible) 
		cout << n << " ";// print each unused number followd by space sorted by set.
	// ask for row , column abnd number .
	cout << "\nEnter row (0-2), column (0-2) and number: ";
	int x, y, num;
	//keep asking while input is invalid.
	while (!(cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9) {
		cin.clear();// reset cin error so it can read again.
		cin.ignore(numeric_limits<std::streamsize>::max(), '\n');// throw away rest of bad line otherwise loob would repeat forever.
		cout << "Invalid input. Enter row (0-2), column (0-2) and number (1-9): ";
	}
	return bgf::Move<int>(x, y, num);// if true and valid build move (row,column<num) and return it.
}