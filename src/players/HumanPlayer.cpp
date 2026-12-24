#include "chess/players/HumanPlayer.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include "chess/core/Board.h"

namespace chess
{
    static PieceType parsePromotionChar(char ch)
    {
        switch (static_cast<char>(std::tolower(static_cast<unsigned char>(ch))))
        {
        case 'r':
            return PieceType::Rook;
        case 'b':
            return PieceType::Bishop;
        case 'n':
            return PieceType::Knight;
        case 'q':
        default:
            return PieceType::Queen;
        }
    }

    static std::string toLowerString(std::string s)
    {
        for (char& ch : s)
        {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return s;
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

    PlayerAction HumanPlayer::getNextAction(const Board& board, const std::vector<Move>& legalMoves)
    {
        while (true)
        {
            std::cout << name_ << " (" << (color_ == Color::White ? "White" : "Black") << ") > ";
            std::string line;
            if (!std::getline(input_, line))
            {
                return PlayerAction{PlayerActionType::Quit, {}, {}};
            }

            std::istringstream iss(line);
            std::string first;
            if (!(iss >> first))
            {
                continue;
            }

            std::string cmd = toLowerString(first);

            if (cmd == "quit")
            {
                return PlayerAction{PlayerActionType::Quit, {}, {}};
            }

            if (cmd == "undo")
            {
                return PlayerAction{PlayerActionType::Undo, {}, {}};
            }

            if (cmd == "save")
            {
                std::string filename;
                if (!(iss >> filename))
                {
                    filename = "saves/save.fen";
                }
                return PlayerAction{PlayerActionType::Save, {}, filename};
            }

            if (cmd == "help")
            {
                std::string sq;
                if (iss >> sq)
                {
                    Position from = Position::fromAlgebraic(toLowerString(sq));
                    if (!from.isValid())
                    {
                        std::cout << "Invalid square.\n";
                        continue;
                    }
                    std::vector<Move> moves = board.getLegalMovesFrom(from);
                    if (moves.empty())
                    {
                        std::cout << "No legal moves from " << from << ".\n";
                    }
                    else
                    {
                        std::cout << "Legal moves from " << from << ":";
                        for (const auto& m : moves)
                        {
                            std::cout << ' ' << m.toString();
                        }
                        std::cout << '\n';
                    }
                }
                else
                {
                    std::cout << "Commands: <from> <to> [q|r|b|n], help <sq>, undo, save [file], quit\n";
                }
                continue;
            }

            std::string fromStr;
            std::string toStr;
            std::string promoStr;
            bool hasExplicitPromo = false;
            PieceType promoType = PieceType::Queen;

            if (cmd.size() == 4 || cmd.size() == 5)
            {
                fromStr = cmd.substr(0, 2);
                toStr = cmd.substr(2, 2);
                if (cmd.size() == 5)
                {
                    promoType = parsePromotionChar(cmd[4]);
                    hasExplicitPromo = true;
                }
            }
            else
            {
                fromStr = cmd;
                std::string second;
                if (!(iss >> second))
                {
                    std::cout << "Illegal move, try again.\n";
                    continue;
                }
                toStr = toLowerString(second);
                if (iss >> promoStr && !promoStr.empty())
                {
                    promoType = parsePromotionChar(promoStr[0]);
                    hasExplicitPromo = true;
                }
            }

            Position from = Position::fromAlgebraic(fromStr);
            Position to = Position::fromAlgebraic(toStr);

            if (!from.isValid() || !to.isValid())
            {
                std::cout << "Illegal move, try again.\n";
                continue;
            }

            auto it = std::find_if(legalMoves.begin(), legalMoves.end(), [&](const Move& m)
            {
                if (m.getFrom() != from || m.getTo() != to)
                {
                    return false;
                }
                if (m.getType() == MoveType::Promotion)
                {
                    return m.getPromotion() == promoType;
                }
                return !hasExplicitPromo;
            });

            if (it != legalMoves.end())
            {
                return PlayerAction{PlayerActionType::PlayMove, *it, {}};
            }

            std::cout << "Illegal move, try again.\n";
        }
    }
}
