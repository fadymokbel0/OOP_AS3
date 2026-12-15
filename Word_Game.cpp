#include "Word_Game.h"
#include <fstream>
#include <cctype>
#include <iostream>
#include <limits>

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {

    std::ifstream file("dic.txt");
    std::string word;

    while (file >> word ) {
        dictionary.insert(word);
    }
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::is_word(int r1, int c1, int r2, int c2, int r3, int c3) const {
    if (board[r1][c1] == BLANK || board[r2][c2] == BLANK || board[r3][c3] == BLANK) {
        return false;
    }

    std::string w;
    w += board[r1][c1];
    w += board[r2][c2];
    w += board[r3][c3];

    return dictionary.count(w) > 0 ;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;

    for (int i = 0; i < 3; ++i) {
        if (is_word(i, 0, i, 1, i, 2)) return true;
        if (is_word(0, i, 1, i, 2, i)) return true;
    }

    if (is_word(0, 0, 1, 1, 2, 2)) return true;
    if (is_word(0, 2, 1, 1, 2, 0)) return true;

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    (void)symbol;
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char c = 'A'; c <= 'Z'; ++c) {
                    moves.emplace_back(i, j, c );
                }
            }
        }
    }
    return moves;
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
        << ", enter row, column (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Example: 1 1 A : ";
    }

    letter = std::toupper(letter);
    return bgf::Move<char>(x, y, letter);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return std::make_shared<bgf::RandomPlayer<char>>(name , symbol ) ;
    };

    return { create_player("Player 1", 'X'), create_player("Player 2", 'O') };
}