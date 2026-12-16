#include "Misere_Game.h"

#include <algorithm>
#include <iostream>
#include <limits>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != BLANK) return false;
    if (s != 'X' && s != 'O') return false;

    board[x][y] = s;
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
    return moves;
}

bool MisereBoard::has_three_in_a_row(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_three_in_a_row('X') && !has_three_in_a_row('O');
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<MisereMinimaxPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-2): ";

    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}

MisereMinimaxPlayer::MisereMinimaxPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent("opponent", symbol == 'X' ? 'O' : 'X', bgf::PlayerType::AI) {}

int MisereMinimaxPlayer::score_after(bgf::Board<char>& b, const bgf::Move<char>& move, bool my_turn) {
    const bgf::Player<char>& me = *this;
    const bgf::Player<char>& mover = my_turn ? me : opponent;

    b.update_board(move);

    int score;
    int bonus = 100 - b.get_n_moves();

    if (b.is_lose(mover)) {
        score = my_turn ? -bonus : bonus;
    }
    else if (b.is_draw(mover)) {
        score = 0;
    }
    else {
        score = minimax(b, !my_turn);
    }

    b.undo_move(move);
    return score;
}

int MisereMinimaxPlayer::minimax(bgf::Board<char>& b, bool my_turn) {
    const bgf::Player<char>& me = *this;
    const bgf::Player<char>& mover = my_turn ? me : opponent;

    int best = my_turn ? -1000 : 1000;
    for (const auto& m : b.get_valid_moves(mover.get_symbol())) {
        int score = score_after(b, m, my_turn);
        best = my_turn ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> work = real->clone();
    if (!work) return std::nullopt;

    std::optional<bgf::Move<char>> best_move;
    int best_score = -1000;

    for (const auto& m : work->get_valid_moves(symbol)) {
        int score = score_after(*work, m, true);
        if (!best_move || score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

void play_misere_game() {
    auto ui      = std::make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();
    auto board   = std::make_shared<MisereBoard>();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
