#include <algorithm>
#include "fourinrow.h"
#include <iostream>
#include <limits>
#include <cstdlib>
namespace bgf
{
    bool fourBoard::update_board(const bgf::Move<char> &move)
    {
        int col = move.get_y();

        if (col >= columns || col < 0)
        {
            return false;
        }
        for (int i = rows - 1; i >= 0; --i)
        {
            if (board[i][col] == ' ')
            {
                board[i][col] = move.get_symbol();
                n_moves++;
                return true;
            }
        }
        return false;
    }
    bool fourBoard::is_win(const bgf::Player<char> &player) const
    {
        char s = player.get_symbol();
        int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                if (board[i][j] != s)
                {
                    continue;
                }
                for (int d = 0; d < 4; d++)
                {
                    int di = dirs[d][0];
                    int dj = dirs[d][1];
                    int count = 0;
                    for (int k = 0; k < 4; k++)
                    {
                        int ni = i + k * di;
                        int nj = j + k * dj;
                        if (!in_bounds(ni, nj) || board[ni][nj] != s)
                        {
                            break;
                        }
                        count++;
                    }
                    if (count == 4)
                    {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    bool fourBoard::is_draw(const bgf::Player<char> &player) const
    {
        return n_moves == 42 && !is_win(player);
    }
    std::vector<bgf::Move<char>> fourBoard::get_valid_moves(char symbol) const
    {
        std::vector<bgf::Move<char>> moves;

        for (int col = 0; col < columns; col++)
        {
            if (board[0][col] == ' ')
            {
                moves.emplace_back(0, col, symbol);
            }
        }
        return moves;
    }
    std::optional<bgf::Move<char>> fourAIPlayer::choose_move()
    {
        const bgf::Board<char> *b = get_board_ptr();
        if (b == nullptr)
        {
            return std::nullopt;
        }

        std::vector<bgf::Move<char>> moves = b->get_valid_moves(get_symbol());
        if (moves.empty())
        {
            return std::nullopt;
        }

        char opp = (get_symbol() == 'X') ? 'O' : 'X';
        fourBoard copy = *static_cast<const fourBoard *>(b);
        bgf::Player<char> me("me", get_symbol(), bgf::PlayerType::AI);

        for (const auto &m : moves)
        {
            fourBoard test = copy;
            test.update_board(m);
            if (test.is_win(me))
            {
                return m;
            }
        }
        bgf::Player<char> enemy("enemy", opp, bgf::PlayerType::AI);

        for (const auto &m : moves)
        {
            fourBoard test = copy;
            bgf::Move<char> oppMove(0, m.get_y(), opp);
            test.update_board(oppMove);
            if (test.is_win(enemy))
            {
                return m;
            }
        }
        bgf::Move<char> best = moves[0];

        for (const auto &m : moves)
        {
            if (std::abs(m.get_y() - 3) < std::abs(best.get_y() - 3))
            {
                best = m;
            }
        }
        return best;
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> fourConsoleUI::setup_players()
    {
        auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
        {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            switch (type)
            {
            case bgf::PlayerType::AI:
             return std::make_shared<bgf::fourAIPlayer>(name, symbol);
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };

        return {
            create_player("Player X", 'X'),
            create_player("Player O", 'O')};
    }
    std::optional<bgf::Move<char>> fourConsoleUI::get_human_move(const bgf::Player<char> &player)
    {
        int col;
        std::cout << "\n"
                  << player.get_name() << " (" << player.get_symbol()
                  << "), enter column (0 to 6): ";

        while (!(std::cin >> col) || col < 0 || col > 6)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a column number between 0 and 6: ";
        }

        return bgf::Move<char>(0, col, player.get_symbol());
    }
}