#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class TIC_TAC_TOW_5x5 : public bgf::Board<char> {
private:
    char blank_symbol = '.';

    int count_three_in_a_row(char sym) const;

public:
    TIC_TAC_TOW_5x5();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class TIC_TAC_TOW_5x5_AI : public bgf::Player<char> {
private:
    int count_sequences(const std::vector<std::vector<char>>& grid, char sym) const;
    int evaluate_cell(std::vector<std::vector<char>>& grid, int r, int c, char my_sym, char opp_sym) const;

public:
    TIC_TAC_TOW_5x5_AI(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class TIC_TAC_TOW_5x5_UI : public bgf::ConsoleUI<char> {
public:
    TIC_TAC_TOW_5x5_UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};