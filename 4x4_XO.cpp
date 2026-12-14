#include "4x4_XO.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>

// ==================== fourbyfourboard ====================

fourbyfourboard::fourbyfourboard()
    : bgf::Board<char>(4, 4, blank) {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool fourbyfourboard::update_board(const bgf::Move<char>& move) {
    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();

    if (!move.has_origin() || !in_bounds(to_x, to_y))
        return false;

    auto origin = move.get_origin();
    int from_x = origin->first;
    int from_y = origin->second;

    if (!in_bounds(from_x, from_y))
        return false;

    if (board[from_x][from_y] != symbol || board[to_x][to_y] != blank)
        return false;

    int distance = std::abs(to_x - from_x) + std::abs(to_y - from_y);
    if (distance != 1)
        return false;

    board[to_x][to_y] = symbol;
    board[from_x][from_y] = blank;
    ++n_moves;
    return true;
}

bool fourbyfourboard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();
    int from_x = origin->first;
    int from_y = origin->second;
    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
        return false;

    if (board[to_x][to_y] != symbol || board[from_x][from_y] != blank)
        return false;

    board[from_x][from_y] = symbol;
    board[to_x][to_y] = blank;
    --n_moves;
    return true;
}

bool fourbyfourboard::is_win(const bgf::Player<char>& player) const {
    const char symbol = player.get_symbol();
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (j + 2 < 4 && board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol)
                return true;

            if (i + 2 < 4 && board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol)
                return true;

            if (i + 2 < 4 && j + 2 < 4 && board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol)
                return true;

            if (i + 2 < 4 && j - 2 >= 0 && board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol)
                return true;
        }
    }
    return false;
}

bool fourbyfourboard::is_draw(const bgf::Player<char>& player) const {
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opponent).empty();
}

std::unique_ptr<bgf::Board<char>> fourbyfourboard::clone() const {
    return std::make_unique<fourbyfourboard>(*this);
}

std::vector<bgf::Move<char>> fourbyfourboard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] != symbol)
                continue;

            for (int direction = 0; direction < 4; ++direction) {
                int next_x = i + dx[direction];
                int next_y = j + dy[direction];
                if (in_bounds(next_x, next_y) && board[next_x][next_y] == blank)
                    moves.emplace_back(next_x, next_y, symbol, i, j);
            }
        }
    }
    return moves;
}

// ==================== fourbyfourAI ====================

fourbyfourAI::fourbyfourAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> fourbyfourAI::choose_move() {
    const bgf::Board<char>* current_board = get_board_ptr();
    if (!current_board)
        return std::nullopt;

    auto* four_board = dynamic_cast<const fourbyfourboard*>(current_board);
    if (!four_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves = four_board->get_valid_moves(symbol);
    if (moves.empty())
        return std::nullopt;

    const char opponent = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> self_probe(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("Opponent", opponent, bgf::PlayerType::HUMAN);

    for (const auto& move : moves) {
        auto copy = four_board->clone();
        copy->update_board(move);
        if (copy->is_win(self_probe))
            return move;
    }

    std::vector<bgf::Move<char>> safer_moves;
    for (const auto& move : moves) {
        auto copy = four_board->clone();
        copy->update_board(move);
        auto opponent_moves = copy->get_valid_moves(opponent);
        bool opponent_can_win = false;

        for (const auto& opponent_move : opponent_moves) {
            auto reply_board = copy->clone();
            reply_board->update_board(opponent_move);
            if (reply_board->is_win(opponent_probe)) {
                opponent_can_win = true;
                break;
            }
        }
        if (!opponent_can_win)
            safer_moves.push_back(move);
    }
    const auto& choices = safer_moves.empty() ? moves : safer_moves;
    return choices[static_cast<std::size_t>(std::rand()) % choices.size()];
}

// ==================== fourbyfourConsoleUI ====================

fourbyfourConsoleUI::fourbyfourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> fourbyfourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<fourbyfourAI>(name, symbol);

        case bgf::PlayerType::HUMAN:

        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return {create_player("Player X", 'X'), create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> fourbyfourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
        << ", enter FROM row and column, then TO row and column (0 to 3): ";

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y) ||
        from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ||
        to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}
