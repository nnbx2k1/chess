#include <filesystem>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include "chess/core/Game.h"
#include "chess/players/HumanPlayer.h"
#include "chess/ui/ConsoleRenderer.h"

namespace fs = std::filesystem;

static void useGameFolder(const char* executable)
{
    std::error_code error;
    fs::path path = fs::canonical("/proc/self/exe", error);
    if (error)
    {
        path = fs::absolute(executable);
    }
    fs::current_path(path.parent_path());
}

static std::string readSavePath(std::istream& input)
{
    std::string name;
    if (!std::getline(input >> std::ws, name))
    {
        return "save.fen";
    }

    fs::path path = fs::path(name).filename();
    if (!path.has_extension() && !fs::exists(path))
    {
        path += ".fen";
    }
    return path.string();
}

static void showMenu()
{
    std::cout << "\n┌─────────────────────────────┐\n";
    std::cout << "│          ♛ CHESS ♔          │\n";
    std::cout << "├─────────────────────────────┤\n";
    std::cout << "│ 1. Start New 2-Player Game  │\n";
    std::cout << "│ 2. Load Saved Game [file]   │\n";
    std::cout << "│ 3. Quit                     │\n";
    std::cout << "└─────────────────────────────┘\n";
    std::cout << "Choice: ";
}

static std::string readName(const std::string& color)
{
    std::cout << color << " player name: ";
    std::string name;
    std::getline(std::cin, name);
    return name.empty() ? color : name;
}

int main(int argc, char* argv[])
{
    if (argc > 0)
    {
        useGameFolder(argv[0]);
    }

    while (true)
    {
        showMenu();
        std::string line;
        if (!std::getline(std::cin, line))
        {
            break;
        }

        std::istringstream input(line);
        std::string choice;
        input >> choice;
        if (choice == "3")
        {
            break;
        }
        if (choice != "1" && choice != "2")
        {
            std::cout << "Invalid choice.\n";
            continue;
        }

        std::string white = "White";
        std::string black = "Black";
        std::string filename;
        if (choice == "1")
        {
            white = readName("White");
            black = readName("Black");
            if (!std::cin)
            {
                break;
            }
        }
        else
        {
            filename = readSavePath(input);
            if (!fs::exists(filename))
            {
                std::cout << "Save file not found: " << filename << '\n';
                continue;
            }
        }

        chess::Game game(
            std::make_unique<chess::HumanPlayer>(white, chess::Color::White),
            std::make_unique<chess::HumanPlayer>(black, chess::Color::Black),
            std::make_unique<chess::ConsoleRenderer>());
        if (choice == "2" && !game.loadGame(filename))
        {
            std::cout << "Unreadable or invalid save file: " << filename << '\n';
            continue;
        }
        game.run();
    }
    return 0;
}
