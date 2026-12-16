#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <string>

class FourInARowBoard : public bgf::Board<char> {
private:
    bool check_four(char sym) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool undo_move(const bgf::Move<char>& move) override;

    int evaluate_board(char aiSym) const;
    bool has_won(char sym) const { return check_four(sym); }
    bool is_full() const { return n_moves >= rows * columns; }
};

class FourInARowSmartPlayer : public bgf::Player<char> {
private:
    int evaluate_window(char c1, char c2, char c3, char c4, char aiSym) const;
    int score_position(const FourInARowBoard& board, char aiSym) const;
    int minimax(FourInARowBoard& board, int depth, int alpha, int beta, bool isMaximizing) const;

public:
    FourInARowSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};