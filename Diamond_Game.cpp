#include "Diamond_Game.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

static const int DIRECTIONS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

DiamondBoard::DiamondBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {
    for (int r = 0; r < SIZE; ++r)
        for (int c = 0; c < SIZE; ++c)
            if (!is_playable(r, c))
                board[r][c] = OUTSIDE;
}

bool DiamondBoard::is_playable(int r, int c) {
    return std::abs(r - 2) + std::abs(c - 2) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (!is_playable(x, y)) return false;
    if (board[x][y] != BLANK) return false;
    if (s != 'X' && s != 'O') return false;

    board[x][y] = s;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_playable(x, y)) return false;
    if (board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
    return moves;
}

int DiamondBoard::longest_run(char symbol, int dr, int dc) const {
    int best = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            int len = 0;
            int rr = r, cc = c;
            while (in_bounds(rr, cc) && board[rr][cc] == symbol) {
                ++len;
                rr += dr;
                cc += dc;
            }
            best = std::max(best, len);
        }
    }
    return best;
}

bool DiamondBoard::has_winning_pattern(char symbol) const {
    int marks = 0;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == symbol) ++marks;
    if (marks < 6) return false;

    int run[4];
    for (int d = 0; d < 4; ++d)
        run[d] = longest_run(symbol, DIRECTIONS[d][0], DIRECTIONS[d][1]);

    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            if (a != b && run[a] >= 4 && run[b] >= 3)
                return true;
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_pattern(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == PLAYABLE_CELLS &&
           !has_winning_pattern('X') && !has_winning_pattern('O');
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<DiamondMinimaxPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-4, inside the diamond): ";

    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent("opponent", symbol == 'X' ? 'O' : 'X', bgf::PlayerType::AI) {}

unsigned long long DiamondMinimaxPlayer::encode(const bgf::Board<char>& b, bool my_turn) const {
    unsigned long long key = 0;
    for (int r = 0; r < b.get_rows(); ++r) {
        for (int c = 0; c < b.get_columns(); ++c) {
            char ch = b.get_cell(r, c);
            int code = (ch == 'X') ? 1 : (ch == 'O') ? 2 : 0;
            key = key * 3 + code;
        }
    }
    return key * 2 + (my_turn ? 1 : 0);
}

int DiamondMinimaxPlayer::score_after(bgf::Board<char>& b, const bgf::Move<char>& move, bool my_turn) {
    const bgf::Player<char>& me = *this;
    const bgf::Player<char>& mover = my_turn ? me : opponent;

    b.update_board(move);

    int score;
    int bonus = 100 - b.get_n_moves();

    if (b.is_win(mover))       score = my_turn ? bonus : -bonus;
    else if (b.is_draw(mover)) score = 0;
    else                       score = minimax(b, !my_turn);

    b.undo_move(move);
    return score;
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& b, bool my_turn) {
    unsigned long long key = encode(b, my_turn);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;

    const bgf::Player<char>& me = *this;
    const bgf::Player<char>& mover = my_turn ? me : opponent;

    int best = my_turn ? -1000 : 1000;
    for (const auto& m : b.get_valid_moves(mover.get_symbol())) {
        int score = score_after(b, m, my_turn);
        best = my_turn ? std::max(best, score) : std::min(best, score);
    }

    memo[key] = best;
    return best;
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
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

void play_diamond_game() {
    auto ui      = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();
    auto board   = std::make_shared<DiamondBoard>();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
