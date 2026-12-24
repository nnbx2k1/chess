#include "chess/ui/ConsoleRenderer.h"
#include <iostream>
#include <sstream>
#include <unordered_map>
#include "chess/core/Board.h"
#include "chess/core/Move.h"
#include "chess/core/Position.h"

namespace chess
{
    static const char* getPieceGlyph(const Piece* piece)
    {
        if (piece->getColor() == Color::White)
        {
            switch (piece->getType())
            {
            case PieceType::King:
                return "♔";
            case PieceType::Queen:
                return "♕";
            case PieceType::Rook:
                return "♖";
            case PieceType::Bishop:
                return "♗";
            case PieceType::Knight:
                return "♘";
            case PieceType::Pawn:
                return "♙";
            default:
                return " ";
            }
        }

        switch (piece->getType())
        {
        case PieceType::King:
            return "♚";
        case PieceType::Queen:
            return "♛";
        case PieceType::Rook:
            return "♜";
        case PieceType::Bishop:
            return "♝";
        case PieceType::Knight:
            return "♞";
        case PieceType::Pawn:
            return "♟";
        default:
            return " ";
        }
    }

    static bool isLastMoveSquare(const Position& pos, const Move* lastMove)
    {
        if (lastMove == nullptr)
        {
            return false;
        }
        return pos == lastMove->getFrom() || pos == lastMove->getTo();
    }

    void ConsoleRenderer::renderBoard(
        const Board& board,
        const Move* lastMove,
        const Position* checkedKing) const
    {
        static const std::unordered_map<PieceType, int> pieceValues = {
            {PieceType::Pawn, 1},
            {PieceType::Knight, 3},
            {PieceType::Bishop, 3},
            {PieceType::Rook, 5},
            {PieceType::Queen, 9},
            {PieceType::King, 0}
        };

        std::ostringstream oss;
        int whiteMaterial = 0;
        int blackMaterial = 0;

        oss << "\033[2J\033[3J\033[H";
        oss << "\n    a  b  c  d  e  f  g  h\n";
        oss << "  ┌────────────────────────┐\n";

        for (int r = 7; r >= 0; --r)
        {
            oss << (r + 1) << " │";
            for (int c = 0; c < 8; ++c)
            {
                Position pos(r, c);
                bool isLight = ((r + c) % 2) != 0;
                bool isCheckSquare = (checkedKing != nullptr && pos == *checkedKing);
                bool isHighlighted = isLastMoveSquare(pos, lastMove);

                int bgCode = isLight ? 252 : 108;
                if (isCheckSquare)
                {
                    bgCode = 210;
                }
                else if (isHighlighted)
                {
                    bgCode = isLight ? 228 : 185;
                }

                const Piece* piece = board.getPieceAt(pos);
                if (piece == nullptr)
                {
                    oss << "\033[48;5;" << bgCode << "m   \033[0m";
                }
                else
                {
                    oss << "\033[48;5;" << bgCode << ";38;5;16m " << getPieceGlyph(piece) << " \033[0m";

                    auto it = pieceValues.find(piece->getType());
                    if (it != pieceValues.end())
                    {
                        if (piece->getColor() == Color::White)
                        {
                            whiteMaterial += it->second;
                        }
                        else if (piece->getColor() == Color::Black)
                        {
                            blackMaterial += it->second;
                        }
                    }
                }
            }
            oss << "│ " << (r + 1) << '\n';
        }

        oss << "  └────────────────────────┘\n";
        oss << "    a  b  c  d  e  f  g  h\n\n";

        int diff = whiteMaterial - blackMaterial;
        oss << "  Material  White: " << whiteMaterial;
        if (diff > 0)
        {
            oss << " (+" << diff << ")";
        }
        oss << "  |  Black: " << blackMaterial;
        if (diff < 0)
        {
            oss << " (+" << -diff << ")";
        }
        oss << '\n';

        if (lastMove != nullptr)
        {
            oss << "  Last move: " << lastMove->toString() << '\n';
        }
        oss << '\n';

        std::cout << oss.str() << std::flush;
    }

    void ConsoleRenderer::renderMessage(const std::string& message) const
    {
        if (message.find("Checkmate!") != std::string::npos)
        {
            std::cout << "\033[32m" << message << "\033[0m\n";
        }
        else if (message.find("Check!") != std::string::npos)
        {
            std::cout << "\033[31m" << message << "\033[0m\n";
        }
        else if (message.find("Stalemate!") != std::string::npos)
        {
            std::cout << "\033[36m" << message << "\033[0m\n";
        }
        else
        {
            std::cout << message << '\n';
        }
    }
}
