#include "word_tic_tac_tow.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <utility>

// ============================================================================
// 1. WordTicTacToeBoard (Board & Dictionary Implementation)
// ============================================================================

WordTicTacToeBoard::WordTicTacToeBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, '.') {
    load_dictionary(dict_file);
}

void WordTicTacToeBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open dictionary file '" << filename << "'.\n";
        return;
    }

    std::string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& ch : word) {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            dictionary.insert(word);
        }
    }
}

bool WordTicTacToeBoard::is_valid_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool WordTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    unsigned char raw_sym = static_cast<unsigned char>(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != blank_symbol || !std::isalpha(raw_sym)) {
        return false;
    }

    board[x][y] = static_cast<char>(std::toupper(raw_sym));
    ++n_moves;
    return true;
}

bool WordTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    // 1. Check all 3 rows (left to right)
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] != blank_symbol && board[r][1] != blank_symbol && board[r][2] != blank_symbol) {
            std::string w{ board[r][0], board[r][1], board[r][2] };
            if (is_valid_word(w)) return true;
        }
    }

    // 2. Check all 3 columns (top to bottom)
    for (int c = 0; c < 3; ++c) {
        if (board[0][c] != blank_symbol && board[1][c] != blank_symbol && board[2][c] != blank_symbol) {
            std::string w{ board[0][c], board[1][c], board[2][c] };
            if (is_valid_word(w)) return true;
        }
    }

    // 3. Check main diagonal (top-left to bottom-right)
    if (board[0][0] != blank_symbol && board[1][1] != blank_symbol && board[2][2] != blank_symbol) {
        std::string w{ board[0][0], board[1][1], board[2][2] };
        if (is_valid_word(w)) return true;
    }

    // 4. Check anti-diagonal (top-right to bottom-left)
    if (board[0][2] != blank_symbol && board[1][1] != blank_symbol && board[2][0] != blank_symbol) {
        std::string w{ board[0][2], board[1][1], board[2][0] };
        if (is_valid_word(w)) return true;
    }

    return false;
}

bool WordTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9) && !is_win(player);
}

std::vector<bgf::Move<char>> WordTicTacToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == blank_symbol) {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    moves.emplace_back(r, c, ch);
                }
            }
        }
    }
    return moves;
}
// ============================================================================
// 2. WordTicTacToeAI 
// ============================================================================

WordTicTacToeAI::WordTicTacToeAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

bool check_win_grid(const std::vector<std::vector<char>>& g,
    const std::unordered_set<std::string>& dict) {
    for (int r = 0; r < 3; ++r) {
        if (g[r][0] != '.' && g[r][1] != '.' && g[r][2] != '.') {
            std::string w{ g[r][0], g[r][1], g[r][2] };
            if (dict.count(w)) return true;
        }
    }
    for (int c = 0; c < 3; ++c) {
        if (g[0][c] != '.' && g[1][c] != '.' && g[2][c] != '.') {
            std::string w{ g[0][c], g[1][c], g[2][c] };
            if (dict.count(w)) return true;
        }
    }
    if (g[0][0] != '.' && g[1][1] != '.' && g[2][2] != '.') {
        std::string w{ g[0][0], g[1][1], g[2][2] };
        if (dict.count(w)) return true;
    }
    if (g[0][2] != '.' && g[1][1] != '.' && g[2][0] != '.') {
        std::string w{ g[0][2], g[1][1], g[2][0] };
        if (dict.count(w)) return true;
    }
    return false;
}

std::optional<bgf::Move<char>> WordTicTacToeAI::choose_move() {
    const auto* word_board = dynamic_cast<const WordTicTacToeBoard*>(get_board_ptr());
    if (!word_board) return std::nullopt;

    const auto& dict = word_board->get_dictionary();
    std::vector<std::vector<char>> grid = word_board->get_board_matrix();

    // 1. If there is an immediate winning move, play it
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[r][c] == '.') {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    grid[r][c] = ch;
                    if (check_win_grid(grid, dict)) {
                        return bgf::Move<char>(r, c, ch);
                    }
                }
                grid[r][c] = '.';
            }
        }
    }

    // 2. If there is no immediate win, play a random letter in the first empty cell
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[r][c] == '.') {
                char random_ch = static_cast<char>('A' + (std::rand() % 26));
                return bgf::Move<char>(r, c, random_ch);
            }
        }
    }
    return std::nullopt;
}
// ============================================================================
// 3. WordTicTacToeUI (Console UI Implementation)
// ============================================================================
WordTicTacToeUI::WordTicTacToeUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordTicTacToeUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { '1', '2' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<WordTicTacToeAI>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> WordTicTacToeUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    while (true) {
        std::cout << "\n" << player.get_name() << ", enter row (0-2), column (0-2), and a letter (A-Z): ";

        if (!(std::cin >> x >> y >> letter)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        if ((letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z')) {
            return bgf::Move<char>(x, y, letter);
        }

        std::cout << "Please enter a valid letter (A-Z).\n";
    }
}