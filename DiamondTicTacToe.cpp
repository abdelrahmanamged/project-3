#include "DiamondTicTacToe.h"

#include <cmath>
#include <iostream>
#include <limits>

// ==================== DiamondXOBoard ====================

DiamondXOBoard::DiamondXOBoard()
    : bgf::Board<char>(7, 7, BLOCKED) { // construct a 7x7 board full of '#'s 
    // Open only the 25 cells that form the diamond inside the 7x7 grid:
    // Row 0:               (0,3)               -> 1 cell
    // Row 1:           (1,2)(1,3)(1,4)         -> 3 cells
    // Row 2:       (2,1)(2,2)(2,3)(2,4)(2,5)   -> 5 cells
    // Row 3:   (3,0)(3,1)(3,2)(3,3)(3,4)(3,5)(3,6) -> 7 cells  (center is (3,3))
    // Row 4:       (4,1)(4,2)(4,3)(4,4)(4,5)   -> 5 cells
    // Row 5:           (5,2)(5,3)(5,4)         -> 3 cells
    // Row 6:               (6,3)               -> 1 cell
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (is_inside_diamond(i, j)) {
                board[i][j] = BLANK; // change cells inside the diamond from '#' to ' '
            }
        }
    }
}

bool DiamondXOBoard::is_inside_diamond(int x, int y) const {
    if (!in_bounds(x, y)) {
        return false;
    }
    // Manhattan distance from the center cell (3, 3) must be at most 3
    return std::abs(x - 3) + std::abs(y - 3) <= 3; // return true if inbound and inside the diamond (i.e., its manhattan distance from the center is at most 3 steps)
}

bool DiamondXOBoard::has_line_in_direction(char s, int dx, int dy, int target_length) const {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (!is_inside_diamond(i, j) || board[i][j] != s) {
                continue;
            }

            int count = 0;
            int x = i;
            int y = j;

            // Step in direction (dx, dy) while marks match 's'
            while (is_inside_diamond(x, y) && board[x][y] == s) {
                ++count;
                if (count == target_length) {
                    return true;
                }
                x += dx;
                y += dy;
            }
        }
    }
    return false;
}

bool DiamondXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // Reject moves outside the diamond or on already-occupied cells
    if (!is_inside_diamond(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // The 4 possible line directions:
    // 0: Horizontal (0, 1)
    // 1: Vertical   (1, 0)
    // 2: Main diag  (1, 1)
    // 3: Anti diag  (1, -1)
    int dx[4] = { 0, 1, 1,  1 };
    int dy[4] = { 1, 0, 1, -1 };

    // Player wins by having a line of 3 in direction d1
    // AND a line of 4 in a DIFFERENT direction d2 (d1 != d2).
    for (int d1 = 0; d1 < 4; ++d1) {
        if (!has_line_in_direction(s, dx[d1], dy[d1], 3)) {
            continue;
        }

        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has_line_in_direction(s, dx[d2], dy[d2], 4)) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondXOBoard::is_draw(const bgf::Player<char>& player) const {
    // There are 25 playable cells in the diamond
    return n_moves == 25 && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (is_inside_diamond(i, j) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::array<std::string, 2> labels = { "Player X", "Player O" };
    std::array<char, 2> symbols = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is unavailable for Diamond Tic-Tac-Toe. Please choose Human or Random Computer.\n";
            type = prompt_player_type(labels[i]);
        }

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6, inside the diamond): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

int main() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<DiamondXOBoard>();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}