#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = '.';
    static constexpr char OUTSIDE = ' ';
    static constexpr int  SIZE = 5;
    static constexpr int  PLAYABLE_CELLS = 13;

    DiamondBoard();

    static bool is_playable(int r, int c);

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

private:
    int longest_run(char symbol, int dr, int dc) const;

    bool has_winning_pattern(char symbol) const;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class DiamondMinimaxPlayer : public bgf::Player<char> {
public:
    DiamondMinimaxPlayer(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;

private:
    bgf::Player<char> opponent;
    std::unordered_map<unsigned long long, int> memo;

    unsigned long long encode(const bgf::Board<char>& b, bool my_turn) const;

    int score_after(bgf::Board<char>& b, const bgf::Move<char>& move, bool my_turn);
    int minimax(bgf::Board<char>& b, bool my_turn);
};

void play_diamond_game();
