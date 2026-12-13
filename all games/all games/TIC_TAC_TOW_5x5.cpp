#include "TIC_TAC_TOW_5x5.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <utility>

// ============================================================================
// 1. TIC_TAC_TOW_5x5 (Board Implementation)
// ============================================================================

TIC_TAC_TOW_5x5::TIC_TAC_TOW_5x5() : bgf::Board<char>(5, 5, '.') {}

int TIC_TAC_TOW_5x5::count_three_in_a_row(char sym) const {
    int count = 0;

    // 1. Horizontal (rows)
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym)
                count++;
        }
    }

    // 2. Vertical (columns)
    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym)
                count++;
        }
    }

    // 3. Main diagonals (top-left to bottom-right)
    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                count++;
        }
    }

    // 4. Anti-diagonals (top-right to bottom-left)
    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 2; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
                count++;
        }
    }

    return count;
}

bool TIC_TAC_TOW_5x5::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != blank_symbol || n_moves >= 24) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool TIC_TAC_TOW_5x5::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(my_sym) > count_three_in_a_row(opp_sym);
}

bool TIC_TAC_TOW_5x5::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(my_sym) < count_three_in_a_row(opp_sym);
}

bool TIC_TAC_TOW_5x5::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(my_sym) == count_three_in_a_row(opp_sym);
}

std::vector<bgf::Move<char>> TIC_TAC_TOW_5x5::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;//nullopt
    //if n<24
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == blank_symbol) {
                moves.emplace_back(r, c, symbol);//push_back
            }
        }
    }
    return moves;
}

// ============================================================================
// 2. TIC_TAC_TOW_5x5_AI (Smart AI Implementation)
// ============================================================================

TIC_TAC_TOW_5x5_AI::TIC_TAC_TOW_5x5_AI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

int TIC_TAC_TOW_5x5_AI::count_sequences(const std::vector<std::vector<char>>& grid, char sym) const {
    int count = 0;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (grid[r][c] == sym && grid[r][c + 1] == sym && grid[r][c + 2] == sym)
                count++;
        }
    }

    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (grid[r][c] == sym && grid[r + 1][c] == sym && grid[r + 2][c] == sym)
                count++;
        }
    }

    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (grid[r][c] == sym && grid[r + 1][c + 1] == sym && grid[r + 2][c + 2] == sym)
                count++;
        }
    }

    for (int r = 0; r <= 2; ++r) {
        for (int c = 2; c < 5; ++c) {
            if (grid[r][c] == sym && grid[r + 1][c - 1] == sym && grid[r + 2][c - 2] == sym)
                count++;
        }
    }

    return count;
}

int TIC_TAC_TOW_5x5_AI::evaluate_cell(std::vector<std::vector<char>>& grid, int r, int c, char my_sym, char opp_sym) const {
    int my_before = count_sequences(grid, my_sym);
    int opp_before = count_sequences(grid, opp_sym);

    // Simulate placing AI symbol
    grid[r][c] = my_sym;
    int my_after = count_sequences(grid, my_sym);

    // Simulate placing Opponent symbol to check threat
    grid[r][c] = opp_sym;
    int opp_after = count_sequences(grid, opp_sym);

    // Restore cell
    grid[r][c] = '.';

    int my_gain = my_after - my_before;
    int opp_threat = opp_after - opp_before;

    // Center control bonus (closer to (2,2) gives more lines)
    int center_bonus = 10 - (std::abs(r - 2) + std::abs(c - 2)) * 2;

    return (my_gain * 100) + (opp_threat * 80) + center_bonus;
}

std::optional<bgf::Move<char>> TIC_TAC_TOW_5x5_AI::choose_move() {
    const bgf::Board<char>* b = get_board_ptr();
    if (!b) return std::nullopt;

    std::vector<std::vector<char>> grid = b->get_board_matrix();
    char my_sym = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    int best_score = -1000000;
    int best_r = -1;
    int best_c = -1;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (grid[r][c] == '.') {
                int score = evaluate_cell(grid, r, c, my_sym, opp_sym);
                if (score > best_score) {
                    best_score = score;
                    best_r = r;
                    best_c = c;
                }
            }
        }
    }

    if (best_r == -1) return std::nullopt;
    return bgf::Move<char>(best_r, best_c, my_sym);
}

// ============================================================================
// 3. TIC_TAC_TOW_5x5_UI (Console UI Implementation)
// ============================================================================

TIC_TAC_TOW_5x5_UI::TIC_TAC_TOW_5x5_UI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TIC_TAC_TOW_5x5_UI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<TIC_TAC_TOW_5x5_AI>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> TIC_TAC_TOW_5x5_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    while (true) {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter row (0-4) and column (0-4): ";
        if (std::cin >> x >> y) {
            return bgf::Move<char>(x, y, player.get_symbol());
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers.\n";
    }
}