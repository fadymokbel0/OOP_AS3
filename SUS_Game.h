#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <string>

class SUSBoard : public bgf::Board<char> {
private:
    int scoreS = 0;
    int scoreU = 0;

    int count_new_sus(int r, int c) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over() const;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool undo_move(const bgf::Move<char>& move) override;

    int get_score_s() const { return scoreS; }
    int get_score_u() const { return scoreU; }
};

class SUSSmartPlayer : public bgf::Player<char> {
private:
    int minimax(SUSBoard& board, bool isMaximizing, int alpha, int beta) const;

public:
    SUSSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};