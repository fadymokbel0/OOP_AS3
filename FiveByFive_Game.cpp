#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5 ,5 , BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_lines(char s) const {
    int count = 0;
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
              int di = dirs[d][0];
              int dj = dirs[d][1];

              int i2 = i + di;
              int j2 = j + dj;

              int i3 = i + 2 * di;
              int j3 = j + 2 * dj;

    if (in_bounds(i3, j3) &&
        board[i][j] == s &&
        board[i2][j2] == s &&
        board[i3][j3] == s) {
        ++count;
    }
}
        }
    }

    return count;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X' ;
    return n_moves == 24 && count_lines(me) > count_lines(other);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return n_moves == 24 && count_lines(me) < count_lines(other);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return n_moves == 24 && count_lines(me) == count_lines(other);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return std::make_shared<bgf::RandomPlayer<char>>(name , symbol ) ;
    };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}