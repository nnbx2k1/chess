#include "chess/ui/ConsoleRenderer.h"
#include <iostream>
#include <sstream>
#include <unordered_map>
#include "chess/core/Board.h"
#include "chess/core/Move.h"
#include "chess/core/Position.h"

namespace chess
{
    static int squareColor(const Position& pos, const Move* lastMove, const Position* checkedKing)
    {
        bool light = (pos.getRow() + pos.getCol()) % 2 != 0;
        if (checkedKing && pos == *checkedKing)
        {
            return 210;
        }
        if (lastMove && (pos == lastMove->getFrom() || pos == lastMove->getTo()))
        {
            return light ? 228 : 185;
        }
        return light ? 252 : 108;
    }

    void ConsoleRenderer::renderBoard(
        const Board& board,
        const Move* lastMove,
        const Position* checkedKing) const
    {
        static const std::unordered_map<char, std::string> symbols = {
            {'K', "♔"}, {'Q', "♕"}, {'R', "♖"}, {'B', "♗"}, {'N', "♘"}, {'P', "♙"},
            {'k', "♚"}, {'q', "♛"}, {'r', "♜"}, {'b', "♝"}, {'n', "♞"}, {'p', "♟"}
        };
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
                int background = squareColor(pos, lastMove, checkedKing);
                const Piece* piece = board.getPieceAt(pos);
                std::string symbol = piece ? symbols.at(piece->getSymbol()) : ".";
                oss << "\033[48;5;" << background << ";38;5;16m " << symbol << " \033[0m";

                if (piece == nullptr)
                {
                    continue;
                }

                int value = pieceValues.at(piece->getType());
                if (piece->getColor() == Color::White)
                {
                    whiteMaterial += value;
                }
                else
                {
                    blackMaterial += value;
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
