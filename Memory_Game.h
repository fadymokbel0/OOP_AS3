#pragma once
#include "XO_Game.h"

class MemoryBoard : public XOBoard {
private:
    static constexpr char BLANK = ' ';

public:
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryConsoleUI : public XOConsoleUI {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};