#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include "chess/core/Game.h"
#include "chess/players/HumanPlayer.h"
#include "chess/ui/ConsoleRenderer.h"

int main()
{
    while (true)
    {
        std::cout << "\n┌─────────────────────────────┐\n";
        std::cout << "│          ♛ CHESS ♔          │\n";
        std::cout << "├─────────────────────────────┤\n";
        std::cout << "│ 1. Start New 2-Player Game  │\n";
        std::cout << "│ 2. Load Saved Game          │\n";
        std::cout << "│ 3. Quit                     │\n";
        std::cout << "└─────────────────────────────┘\n";
        std::cout << "Choice: ";

        int choice = 0;
        if (!(std::cin >> choice))
        {
            if (std::cin.eof())
            {
                return 0;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1)
        {
            std::string whiteName;
            std::string blackName;

            std::cout << "White player name: ";
            std::getline(std::cin, whiteName);
            if (whiteName.empty())
            {
                whiteName = "White";
            }

            std::cout << "Black player name: ";
            std::getline(std::cin, blackName);
            if (blackName.empty())
            {
                blackName = "Black";
            }

            chess::Game game(
                std::make_unique<chess::HumanPlayer>(whiteName, chess::Color::White),
                std::make_unique<chess::HumanPlayer>(blackName, chess::Color::Black),
                std::make_unique<chess::ConsoleRenderer>());
            game.run();
        }
        else if (choice == 2)
        {
            chess::Game game(
                std::make_unique<chess::HumanPlayer>("White", chess::Color::White),
                std::make_unique<chess::HumanPlayer>("Black", chess::Color::Black),
                std::make_unique<chess::ConsoleRenderer>());
            if (!game.loadGame())
            {
                std::cout << "Could not load saves/save.fen (no valid save found).\n";
                continue;
            }
            game.run();
        }
        else if (choice == 3)
        {
            break;
        }
        else
        {
            std::cout << "Invalid choice.\n";
        }
    }

    return 0;
}
