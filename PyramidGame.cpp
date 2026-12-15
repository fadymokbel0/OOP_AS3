#include "PyramidGame.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>



pyramidboard::pyramidboard()
    : bgf::Board<char>(3, 5, blank) {
}

bool pyramidboard::valid_cell(int x, int y) const {
    if (!in_bounds(x, y))
        return false;

    if (x == 0)
        return y == 2;

    if (x == 1)
        return y >= 1 && y <= 3;
    return x == 2;
}

bool pyramidboard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!valid_cell(x, y) || board[x][y] != blank)
        return false;

    if (sym != 'X' && sym != 'O')
        return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool pyramidboard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!valid_cell(x, y) || board[x][y] != move.get_symbol())
        return false;

    board[x][y] = blank;
    --n_moves;
    return true;
}

bool pyramidboard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (!valid_cell(i, j) || board[i][j] != s)
                continue;

            for (const auto& direction : directions) {
                int dx = direction[0];
                int dy = direction[1];
                int x2 = i + dx;
                int y2 = j + dy;
                int x3 = i + 2 * dx;
                int y3 = j + 2 * dy;

                if (valid_cell(x2, y2) && valid_cell(x3, y3) &&
                    board[x2][y2] == s && board[x3][y3] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool pyramidboard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> pyramidboard::clone() const {
    return std::make_unique<pyramidboard>(*this);
}

std::vector<bgf::Move<char>>
pyramidboard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (valid_cell(i, j) && board[i][j] == blank)
                moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

pyramidconsoleUI::pyramidconsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
pyramidconsoleUI::setup_players() {
    auto create_player = [this](const std::string& label,char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::HUMAN:

        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
    };
    return {
        create_player("Player X", 'X'),create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
pyramidconsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
    int x, y;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol()
        << "), enter row and column (0-based): ";

    while (!(std::cin >> x >> y) ||
        x < 0 || x > 2 || y < 0 || y > 4 ||
        !((x == 0 && y == 2) ||
          (x == 1 && y >= 1 && y <= 3) ||
          (x == 2 && y >= 0 && y <= 4))) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid position. Enter a valid row and column: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}