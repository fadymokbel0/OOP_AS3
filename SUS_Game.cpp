#include "SUS_Game.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <algorithm>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = '.';
        }
    }
}

int SUSBoard::count_new_sus(int r, int c) const {
    int count = 0;

    if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S') {
        count++;
    }

    if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S') {
        count++;
    }

    if (r == c) {
        if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
            count++;
        }
    }

    if (r + c == 2) {
        if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
            count++;
        }
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (r < 0 || r >= rows || c < 0 || c >= columns || board[r][c] != '.') {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    board[r][c] = sym;
    n_moves++;

    int points = count_new_sus(r, c);
    if (sym == 'S') {
        scoreS += points;
    }
    else {
        scoreU += points;
    }

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    if (sym == 'S') return scoreS > scoreU;
    if (sym == 'U') return scoreU > scoreS;
    return false;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    if (sym == 'S') return scoreS < scoreU;
    if (sym == 'U') return scoreU < scoreS;
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9) && (scoreS == scoreU);
}

bool SUSBoard::game_is_over() const {
    return n_moves >= 9;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == '.') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    if (r >= 0 && r < rows && c >= 0 && c < columns && board[r][c] != '.') {
        char sym = board[r][c];
        int points = count_new_sus(r, c);
        if (sym == 'S') scoreS -= points;
        else if (sym == 'U') scoreU -= points;

        board[r][c] = '.';
        n_moves--;
        return true;
    }
    return false;
}

SUSSmartPlayer::SUSSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int SUSSmartPlayer::minimax(SUSBoard& board, bool isMaximizing, int alpha, int beta) const {
    char aiSym = static_cast<char>(std::toupper(static_cast<unsigned char>(get_symbol())));
    char oppSym = (aiSym == 'S') ? 'U' : 'S';

    if (board.game_is_over()) {
        int diff = (aiSym == 'S') ? (board.get_score_s() - board.get_score_u())
            : (board.get_score_u() - board.get_score_s());
        if (diff > 0) return 100 + diff;
        if (diff < 0) return -100 + diff;
        return 0;
    }

    char currentSym = isMaximizing ? aiSym : oppSym;
    auto moves = board.get_valid_moves(currentSym);

    if (isMaximizing) {
        int bestScore = -10000;
        for (const auto& move : moves) {
            board.update_board(move);
            int score = minimax(board, false, alpha, beta);
            board.undo_move(move);
            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) break;
        }
        return bestScore;
    }
    else {
        int bestScore = 10000;
        for (const auto& move : moves) {
            board.update_board(move);
            int score = minimax(board, true, alpha, beta);
            board.undo_move(move);
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) break;
        }
        return bestScore;
    }
}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move() {
    const bgf::Board<char>* bPtr = this->get_board_ptr();
    if (!bPtr) return std::nullopt;

    auto cloned = bPtr->clone();
    auto* susBoard = dynamic_cast<SUSBoard*>(cloned.get());
    if (!susBoard) return std::nullopt;

    char aiSym = static_cast<char>(std::toupper(static_cast<unsigned char>(get_symbol())));
    auto moves = susBoard->get_valid_moves(aiSym);
    if (moves.empty()) return std::nullopt;

    int bestScore = -10000;
    bgf::Move<char> bestMove = moves[0];

    for (const auto& move : moves) {
        susBoard->update_board(move);
        int score = minimax(*susBoard, false, -10000, 10000);
        susBoard->undo_move(move);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    std::cout << get_name() << " [Smart AI - " << aiSym << "] plays ("
        << bestMove.get_x() << ", " << bestMove.get_y() << ")\n";
    return bestMove;
}

SUSConsoleUI::SUSConsoleUI() {
    display_message("Welcome to SUS Game! Form 'S-U-S' to score points.");
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " [" << player.get_symbol() << "], enter row (0-2) and col (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'S', 'U' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + std::string(1, symbols[i]) + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<SUSSmartPlayer>(name, symbols[i]);
        }
    }
    return players;
}