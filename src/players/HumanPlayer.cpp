#include "chess/players/HumanPlayer.h"
#include <algorithm>
#include <cctype>
#include <sstream>

namespace chess
{
    static std::string toLower(std::string text)
    {
        for (char& ch : text)
        {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return text;
    }

    static void showHelp(const std::string& square, const std::vector<Move>& legalMoves)
    {
        if (square.empty())
        {
            std::cout << "Commands: e2 e4, e2e4, e7 e8 [q|r|b|n], help <square>, undo, save [file], quit\n";
            return;
        }

        Position from = Position::fromAlgebraic(toLower(square));
        if (!from.isValid())
        {
            std::cout << "Invalid square.\n";
            return;
        }

        std::ostringstream choices;
        for (const Move& move : legalMoves)
        {
            if (move.getFrom() == from)
            {
                choices << ' ' << move.toString();
            }
        }
        if (choices.str().empty())
        {
            std::cout << "No legal moves from " << from << ".\n";
        }
        else
        {
            std::cout << "Legal moves from " << from << ":" << choices.str() << '\n';
        }
    }

    static std::string readMove(std::string text, std::istream& input)
    {
        std::string to;
        if (text.size() == 2 && input >> to)
        {
            if (to.size() != 2)
            {
                return "";
            }
            text += to;
        }

        std::string promotion;
        if (input >> promotion)
        {
            if (text.size() != 4 || promotion.size() != 1)
            {
                return "";
            }
            text += promotion;
        }
        std::string extra;
        if (input >> extra)
        {
            return "";
        }
        return toLower(text);
    }

    HumanPlayer::HumanPlayer(const std::string& name, Color color, std::istream& input)
        : name_(name), color_(color), input_(input)
    {
    }

    std::string HumanPlayer::getName() const
    {
        return name_;
    }

    Color HumanPlayer::getColor() const
    {
        return color_;
    }

    PlayerAction HumanPlayer::getNextAction(const Board&, const std::vector<Move>& legalMoves)
    {
        while (true)
        {
            std::cout << name_ << " (" << (color_ == Color::White ? "White" : "Black") << ") > ";
            std::string line;
            if (!std::getline(input_, line))
            {
                return {PlayerActionType::Quit};
            }

            std::istringstream input(line);
            std::string command;
            if (!(input >> command))
            {
                continue;
            }

            command = toLower(command);
            if (command == "quit")
            {
                return {PlayerActionType::Quit};
            }
            if (command == "undo")
            {
                return {PlayerActionType::Undo};
            }
            if (command == "save")
            {
                std::string filename;
                if (!std::getline(input >> std::ws, filename))
                {
                    filename = "saves/save.fen";
                }
                return {PlayerActionType::Save, {}, filename};
            }
            if (command == "help")
            {
                std::string square;
                input >> square;
                showHelp(square, legalMoves);
                continue;
            }

            std::string text = readMove(command, input);
            auto it = std::find_if(legalMoves.begin(), legalMoves.end(), [&text](const Move& move)
            {
                if (text.size() == 4 && move.getType() == MoveType::Promotion)
                {
                    return move.toString() == text + 'q';
                }
                return move.toString() == text;
            });
            if (it != legalMoves.end())
            {
                return {PlayerActionType::PlayMove, *it};
            }
            std::cout << "Illegal move, try again.\n";
        }
    }
}
