#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_Game.h"
#include "Numerical_Game.h"
#include "Infinity_XO.h"
#include <iostream>
#include <limits>
#include "4x4_XO.h"
#include "FiveByFive_Game.h"
#include "PyramidGame.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "Word_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playDiamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void SUS_Game() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void FourInARow_Game() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playMisere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playWord() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void playfourbyfour() {
    auto ui = std::make_shared<fourbyfourConsoleUI>();
    auto board = std::make_shared<fourbyfourboard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void pyramidgame() {
    auto ui = std::make_shared<pyramidconsoleUI>();
    auto board = std::make_shared<pyramidboard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n        ^^^^^^^^^^^^^^^^^^^^^^^^^^\n"
            << "             Tic-Tac-Toe game\n"
            << "'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'\n"
            << "                                                 \n"
            << "                  1. Play\n"
            << "                  0. Exit\n"
            << "                                                 \n"
            << "                  Choose: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            int gamechoice;
            std::cout << "\n        ^^^^^^^^^^^^^^^^^^^^^^^^^^\n"
                << "                games menu\n"
                << "'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'-'\n"
                << "                                                         \n"
                << "            1. SUS (3x3)\n"
                << "            2. Four-in-a-Row (6x7)\n"
                << "            3. 5x5 Tic-Tac-Toe\n"
                << "            4. Word Tic-Tac-Toe\n"
                << "            5. Misere Tic-Tac-Toe\n"
                << "            6. Diamond Tic-Tac-Toe\n"
                << "            7. 4x4 Tic-Tac-Toe\n"
                << "            8. Pyramid Tic-Tac-Toe\n"
                << "            9. Memory X-O (3x3)\n"
                << "            10. Numerical Tic-Tac-Toe (Group Game)\n"
                << "            11. Classic X-O (3x3)\n"
                << "            12. Infinity Tic-Tac-Toe (Group Game)\n"
                << "            0. back\n"
                << "                                                         \n"
                << "            Choose a game: ";

            if (!(std::cin >> gamechoice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            switch (gamechoice) {
            case 1:
                SUS_Game();
                break;

            case 2:
                FourInARow_Game();
                break;

            case 10:
                play_numerical();
                break;

            case 9:
                play_memory();
                break;

            case 3:
                play_five_by_five();
                break;  
            case 4:
                playWord();
                break;
            case 5:
                playMisere();
                break;
            case 6:
                playDiamond();
                break;

            case 7:
                playfourbyfour();
                break;
                
            case 8:
                pyramidgame();
                break;

            case 11:
                play_xo();
                break;

            case 12:
                play_infinity();
                break;

            case 0:
                break;

            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
            }
        }
    }
    return 0;
}
