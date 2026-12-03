#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

/**
 * @class NumericalBoard
 * @brief Manages the 3x3 board and rules for Numerical Tic-Tac-Toe.
 *        Inherits from bgf::Board<int> because cells store integers (1..9) instead of chars.
 *        - Player 1 uses odd numbers:  {1, 3, 5, 7, 9}
 *        - Player 2 uses even numbers: {2, 4, 6, 8}
 *        - Win condition: Any row, column, or diagonal summing to 15 (with no empty cells).
 */
class NumericalBoard : public bgf::Board<int> {
private:
    // Represents an unplayed cell on the 3x3 grid
    static constexpr int EMPTY = 0;

    // Tracks remaining unused numbers for each player
    std::set<int> odd_numbers;   // Initialized in constructor with {1, 3, 5, 7, 9}
    std::set<int> even_numbers;  // Initialized in constructor with {2, 4, 6, 8}

    /**
     * @brief Helper method to check if three cells form a winning line.
     * @return true if none of (a, b, c) is EMPTY and (a + b + c == 15).
     */
    bool is_valid_line(int a, int b, int c) const;

public:
    /**
     * @brief Constructor: Calls bgf::Board<int>(3, 3, EMPTY) and populates
     *        odd_numbers {1, 3, 5, 7, 9} and even_numbers {2, 4, 6, 8}.
     */
    NumericalBoard();

    /**
     * @brief Validates and applies a player's move to the board.
     * @param move Contains target (x, y) and the chosen number in move.get_symbol().
     * @return true if (x, y) is in bounds and EMPTY, and the chosen number belongs
     *         to the current turn's player (n_moves % 2 == 0 -> odd, else -> even)
     *         and hasn't been used yet. Removes the number from the set and increments n_moves.
     */
    bool update_board(const bgf::Move<int>& move) override;

    /**
     * @brief Checks if any row, column, or diagonal sums to 15 using is_valid_line().
     * @param player The player who just made a move.
     * @return true if a winning line of 15 exists on the board.
     */
    bool is_win(const bgf::Player<int>& player) const override;

    /**
     * @brief Checks if the game ended in a draw.
     * @return true if all 9 cells are filled (n_moves == 9) and !is_win(player).
     */
    bool is_draw(const bgf::Player<int>& player) const override;

    /**
     * @brief Generates all legal (x, y, number) moves for the given player symbol
     *        (symbol == 1 -> odd_numbers, symbol == 2 -> even_numbers).
     *        Enables bgf::RandomPlayer<int> to work automatically.
     */
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

/**
 * @class NumericalConsoleUI
 * @brief Handles terminal setup and user input for Numerical Tic-Tac-Toe.
 */
class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    /**
     * @brief Constructor: Sets cell display width (e.g., 3) via bgf::ConsoleUI<int>(3).
     */
    NumericalConsoleUI();

    /**
     * @brief Creates Player 1 (symbol = 1, Odd) and Player 2 (symbol = 2, Even).
     *        Uses prompt_player_name() and prompt_player_type() to support Human or RandomPlayer.
     */
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;

    /**
     * @brief Prompts the human player (1 for Odd, 2 for Even) to enter row x (0..2),
     *        column y (0..2), and their chosen number, returning bgf::Move<int>(x, y, num).
     */
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};