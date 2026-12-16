#include "FourInARow_Game.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <algorithm>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = '.';
        }
    }
}

bool FourInARowBoard::check_four(char sym) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym) {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym) {
                return true;
            }
        }
    }

    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (col < 0 || col >= columns) {
        return false;
    }

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == '.') {
            board[r][col] = sym;
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    return check_four(sym);
}

bool FourInARowBoard::is_lose(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp = (sym == 'X') ? 'O' : 'X';
    return check_four(opp);
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == rows * columns) && !check_four('X') && !check_four('O');
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int order[7] = { 3, 2, 4, 1, 5, 0, 6 };
    for (int idx = 0; idx < columns; ++idx) {
        int c = order[idx];
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][c] == '.') {
                moves.emplace_back(r, c, symbol);
                break;
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != '.') {
            board[r][col] = '.';
            n_moves--;
            return true;
        }
    }
    return false;
}

FourInARowSmartPlayer::FourInARowSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int FourInARowSmartPlayer::evaluate_window(char c1, char c2, char c3, char c4, char aiSym) const {
    char oppSym = (aiSym == 'X') ? 'O' : 'X';
    int aiCount = 0;
    int oppCount = 0;
    int emptyCount = 0;

    char cells[4] = { c1, c2, c3, c4 };
    for (char ch : cells) {
        if (ch == aiSym) aiCount++;
        else if (ch == oppSym) oppCount++;
        else emptyCount++;
    }

    if (aiCount == 4) return 100;
    if (aiCount == 3 && emptyCount == 1) return 5;
    if (aiCount == 2 && emptyCount == 2) return 2;
    if (oppCount == 3 && emptyCount == 1) return -4;

    return 0;
}

int FourInARowSmartPlayer::score_position(const FourInARowBoard& board, char aiSym) const {
    int score = 0;
    const auto& mat = board.get_board_matrix();
    int rows = board.get_rows();
    int cols = board.get_columns();

    int centerCol = cols / 2;
    int centerCount = 0;
    for (int r = 0; r < rows; ++r) {
        if (mat[r][centerCol] == aiSym) centerCount++;
    }
    score += centerCount * 3;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            score += evaluate_window(mat[r][c], mat[r][c + 1], mat[r][c + 2], mat[r][c + 3], aiSym);
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < cols; ++c) {
            score += evaluate_window(mat[r][c], mat[r + 1][c], mat[r + 2][c], mat[r + 3][c], aiSym);
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            score += evaluate_window(mat[r][c], mat[r + 1][c + 1], mat[r + 2][c + 2], mat[r + 3][c + 3], aiSym);
        }
    }

    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            score += evaluate_window(mat[r][c], mat[r - 1][c + 1], mat[r - 2][c + 2], mat[r - 3][c + 3], aiSym);
        }
    }

    return score;
}

int FourInARowSmartPlayer::minimax(FourInARowBoard& board, int depth, int alpha, int beta, bool isMaximizing) const {
    char aiSym = static_cast<char>(std::toupper(static_cast<unsigned char>(get_symbol())));
    char oppSym = (aiSym == 'X') ? 'O' : 'X';

    if (board.has_won(aiSym)) return 10000 + depth;
    if (board.has_won(oppSym)) return -10000 - depth;
    if (board.is_full() || depth == 0) {
        return score_position(board, aiSym);
    }

    char currentSym = isMaximizing ? aiSym : oppSym;
    auto moves = board.get_valid_moves(currentSym);

    if (isMaximizing) {
        int maxEval = -100000;
        for (const auto& move : moves) {
            board.update_board(move);
            int eval = minimax(board, depth - 1, alpha, beta, false);
            board.undo_move(move);
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    }
    else {
        int minEval = 100000;
        for (const auto& move : moves) {
            board.update_board(move);
            int eval = minimax(board, depth - 1, alpha, beta, true);
            board.undo_move(move);
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

std::optional<bgf::Move<char>> FourInARowSmartPlayer::choose_move() {
    const bgf::Board<char>* bPtr = this->get_board_ptr();
    if (!bPtr) return std::nullopt;

    auto cloned = bPtr->clone();
    auto* fBoard = dynamic_cast<FourInARowBoard*>(cloned.get());
    if (!fBoard) return std::nullopt;

    char aiSym = static_cast<char>(std::toupper(static_cast<unsigned char>(get_symbol())));
    auto moves = fBoard->get_valid_moves(aiSym);
    if (moves.empty()) return std::nullopt;

    int bestScore = -100000;
    bgf::Move<char> bestMove = moves[0];

    for (const auto& move : moves) {
        fBoard->update_board(move);
        int score = minimax(*fBoard, 5, -100000, 100000, false);
        fBoard->undo_move(move);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    std::cout << get_name() << " [Smart AI - " << aiSym << "] drops in column "
        << bestMove.get_y() << "\n";
    return bestMove;
}

FourInARowConsoleUI::FourInARowConsoleUI() {
    display_message("Welcome to Four-in-a-Row (6x7)! Connect 4 symbols to win.");
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << player.get_name() << " [" << player.get_symbol() << "], enter column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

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
            players[i] = std::make_shared<FourInARowSmartPlayer>(name, symbols[i]);
        }
    }
    return players;
}