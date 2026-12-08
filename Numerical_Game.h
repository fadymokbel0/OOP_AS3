#pragma once
#include "BoardGame_Framework.h"
#include <set>
#include <vector>
#include <array>
#include <string>

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    std::set<int> used_numbers;

    bool is_valid_number_for_turn(int num) const;
    bool check_line_sum(int r1, int c1, int r2, int c2, int r3, int c3) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int player_parity) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
private:
    bgf::PlayerType prompt_group_player_type(const std::string& label);

public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};