#include "Numerical_Game.h"
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::is_valid_number_for_turn(int num) const {
    if (num < 1 || num > 9) return false;
    if (used_numbers.count(num) > 0) return false;

    bool is_player1_turn = (n_moves % 2 == 0);
    if (is_player1_turn && (num % 2 == 0)) return false;
    if (!is_player1_turn && (num % 2 != 0)) return false;

    return true;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (!is_valid_number_for_turn(val)) {
        return false;
    }

    board[x][y] = val;
    used_numbers.insert(val);
    ++n_moves;
    return true;
}

bool NumericalBoard::check_line_sum(int r1, int c1, int r2, int c2, int r3, int c3) const {
    if (board[r1][c1] == BLANK || board[r2][c2] == BLANK || board[r3][c3] == BLANK) {
        return false;
    }
    return (board[r1][c1] + board[r2][c2] + board[r3][c3]) == 15;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    (void)player;

    for (int i = 0; i < 3; ++i) {
        if (check_line_sum(i, 0, i, 1, i, 2)) return true;
        if (check_line_sum(0, i, 1, i, 2, i)) return true;
    }

    if (check_line_sum(0, 0, 1, 1, 2, 2)) return true;
    if (check_line_sum(0, 2, 1, 1, 2, 0)) return true;

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_parity) const {
    std::vector<bgf::Move<int>> moves;
    std::vector<int> available_nums;

    int start = (player_parity % 2 != 0) ? 1 : 2;
    for (int num = start; num <= 9; num += 2) {
        if (used_numbers.count(num) == 0) {
            available_nums.push_back(num);
        }
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int num : available_nums) {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

bgf::PlayerType NumericalConsoleUI::prompt_group_player_type(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> ";
    int choice = 1;
    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int parity_symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_group_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, parity_symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, parity_symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1 (Odd numbers: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even numbers: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    bool is_odd = (player.get_symbol() % 2 != 0);

    std::cout << "\n" << player.get_name()
        << (is_odd ? " [Odd: 1,3,5,7,9]" : " [Even: 2,4,6,8]")
        << ", enter row (0-2), col (0-2), and your number: ";

    while (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input format. Enter three integers (row col number): ";
    }

    return bgf::Move<int>(x, y, num);
}