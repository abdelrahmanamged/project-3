#pragma once
#include "BoardGame_Framework.h"
#include <iostream>
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace bgf
{
    class susBoard : public bgf::Board<char>
    {
    private:
        int sscore = 0;
        int uscore = 0;

    public:
        susBoard() : bgf::Board<char>(3, 3, ' ')  {}
        bool update_board(const bgf::Move<char> &move) override;
        bool is_win(const bgf::Player<char> &player) const override;
        bool is_draw(const bgf::Player<char> &player) const override;
        bool is_lose(const Player<char> &player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };
    class susConsoleUI : public bgf::ConsoleUI<char>
    {
    public:
        susConsoleUI() = default;

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    };

}
