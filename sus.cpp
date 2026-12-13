#include <algorithm>
#include "sus.h"
#include <iostream>
#include <limits>

namespace bgf
{
    bool susBoard::update_board(const bgf::Move<char> &move)
    {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != ' ' || (sym != 'S' && sym != 'U'))
        {
            return false;
        }
        board[x][y] = sym;
        ++n_moves;
        int points = 0;
        auto is_sus = [](char a, char b, char c)
        {
            return a == 'S' && b == 'U' && c == 'S';
        };
        if (is_sus(board[x][0], board[x][1], board[x][2]) == true)
        {
            points++;
        }
        if (is_sus(board[0][y], board[1][y], board[2][y]) == true)
        {
            points++;
        }
        if (x == y && is_sus(board[0][0], board[1][1], board[2][2]) == true)
        {
            points++;
        }
        if (x + y == 2 && is_sus(board[0][2], board[1][1], board[2][0]) == true)
        {
            points++;
        }
        if (sym == 'S')
        {
            sscore += points;
        }
        else
        {
            uscore += points;
        }
        return true;
    }
    bool susBoard::is_win(const bgf::Player<char> &player) const
    {
        int my_score = 0;
        int opp_score = 0;

        if (n_moves < 9)
            return false;
        if (player.get_symbol() == 'S')
        {
            my_score = sscore;
            opp_score = uscore;
        }
        else if (player.get_symbol() == 'U')
        {
            my_score = uscore;
            opp_score = sscore;
        }
        return my_score > opp_score;
    }

    bool susBoard::is_draw(const bgf::Player<char> &player) const
    {
        int my_score = 0;
        int opp_score = 0;

        if (n_moves < 9)
            return false;
        if (player.get_symbol() == 'S')
        {
            my_score = sscore;
            opp_score = uscore;
        }
        else if (player.get_symbol() == 'U')
        {
            my_score = uscore;
            opp_score = sscore;
        }
        return my_score == opp_score;
    }
    bool susBoard::is_lose(const bgf::Player<char> &player) const
    {
        int my_score = 0;
        int opp_score = 0;
        if (n_moves < 9)
            return false;
        if (player.get_symbol() == 'S')
        {
            my_score = sscore;
            opp_score = uscore;
        }
        else if (player.get_symbol() == 'U')
        {
            my_score = uscore;
            opp_score = sscore;
        }
        return my_score < opp_score;
    }
    class susAIPlayer : public bgf::Player<char>
    {
    private:
        using Grid = std::array<std::array<char, 3>, 3>;

        // عدد SUS اللي اتكوّنت من الخانة (x, y) بعد ما اتلعبت
        static int points_at(const Grid &g, int x, int y)
        {
            auto is_sus = [](char a, char b, char c)
            {
                return a == 'S' && b == 'U' && c == 'S';
            };
            int p = 0;
            if (is_sus(g[x][0], g[x][1], g[x][2]))
                p++;
            if (is_sus(g[0][y], g[1][y], g[2][y]))
                p++;
            if (x == y && is_sus(g[0][0], g[1][1], g[2][2]))
                p++;
            if (x + y == 2 && is_sus(g[0][2], g[1][1], g[2][0]))
                p++;
            return p;
        }

        // بترجّع (نقط الـ AI - نقط الخصم) من هنا لحد آخر اللعبة
        int minimax(Grid &g, char turn_sym, int alpha, int beta) const
        {
            char other = (turn_sym == 'S') ? 'U' : 'S';
            bool maximizing = (turn_sym == this->symbol);
            bool any_move = false;
            int best = maximizing ? -1000 : 1000;

            for (int i = 0; i < 3; ++i)
            {
                for (int j = 0; j < 3; ++j)
                {
                    if (g[i][j] != ' ')
                        continue;
                    any_move = true;

                    g[i][j] = turn_sym;
                    int gain = points_at(g, i, j);
                    int value = (maximizing ? gain : -gain) + minimax(g, other, alpha, beta);
                    g[i][j] = ' ';

                    if (maximizing)
                    {
                        best = std::max(best, value);
                        alpha = std::max(alpha, best);
                    }
                    else
                    {
                        best = std::min(best, value);
                        beta = std::min(beta, best);
                    }
                    if (beta <= alpha)
                        return best;
                }
            }
            return any_move ? best : 0;
        }

    public:
        susAIPlayer(std::string name, char symbol)
            : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

        std::optional<bgf::Move<char>> choose_move() override
        {
            const bgf::Board<char> *b = this->get_board_ptr();
            if (!b)
                return std::nullopt;

            const auto &m = b->get_board_matrix();
            Grid g;
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    g[i][j] = m[i][j];

            char other = (this->symbol == 'S') ? 'U' : 'S';
            int best_value = -1000, bx = -1, by = -1;

            for (int i = 0; i < 3; ++i)
            {
                for (int j = 0; j < 3; ++j)
                {
                    if (g[i][j] != ' ')
                        continue;

                    g[i][j] = this->symbol;
                    int value = points_at(g, i, j) + minimax(g, other, -1000, 1000);
                    g[i][j] = ' ';

                    if (value > best_value)
                    {
                        best_value = value;
                        bx = i;
                        by = j;
                    }
                }
            }
            if (bx == -1)
                return std::nullopt;
            return bgf::Move<char>(bx, by, this->symbol);
        }
    };
    std::vector<bgf::Move<char>> susBoard::get_valid_moves(char symbol) const
    {
        std::vector<bgf::Move<char>> moves;
        moves.reserve(9 - n_moves);

        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < columns; ++j)
            {
                if (board[i][j] == ' ')
                {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }
        return moves;
    }
    std::array<std::shared_ptr<bgf::Player<char>>, 2> susConsoleUI::setup_players()
    {
        auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
        {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            switch (type)
            {
            case bgf::PlayerType::AI:
                return std::make_shared<susAIPlayer>(name, symbol);
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };
        bool z = true;
        char x, y;
        while (z)
        {

            std::cout << "please choose what you want to play from S or U in upper case " << "\n";
            std::cin >> x;
            if (x == 'S')
            {
                y = 'U';
                z = false;
            }
            else if (x == 'U')
            {
                y = 'S';
                z = false;
            }
            else
            {
                std::cout << "your input is wrong \n";
            }
        }
        return {
            create_player("first player", x),
            create_player("second player", y)};
    }
    std::optional<bgf::Move<char>> susConsoleUI::get_human_move(const bgf::Player<char> &player)
    {
        int x, y;
        std::cout << "\n"
                  << player.get_name() << " (" << player.get_symbol()
                  << "), enter x and y (0 to 2): ";

        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}