#pragma once
#include "BoardGame_Framework.h"
#include <set>
#include <string>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::set<std::string> dictionary;
    bool is_word(int r1, int c1, int r2, int c2, int r3, int c3) const;

public:
    WordBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};