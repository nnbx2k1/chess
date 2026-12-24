#include "chess/ui/ConsoleRenderer.h"
#include <iostream>
#include <sstream>
#include <unordered_map>
#include "chess/core/Board.h"

namespace chess
{
    void ConsoleRenderer::renderBoard(const Board& board) const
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

        oss << "\n  +-----------------+\n";
        for (int r = 7; r >= 0; --r)
        {
            oss << (r + 1) << " | ";
            for (int c = 0; c < 8; ++c)
            {
                const Piece* piece = board.getPieceAt(Position(r, c));
                if (piece == nullptr)
                {
                    oss << ". ";
                }
                else
                {
                    oss << piece->getSymbol() << ' ';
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
            oss << "|\n";
        }
        oss << "  +-----------------+\n";
        oss << "    a b c d e f g h\n";
        oss << "Material - White: " << whiteMaterial << " | Black: " << blackMaterial << "\n\n";

        std::cout << oss.str();
    }

    void ConsoleRenderer::renderMessage(const std::string& message) const
    {
        std::cout << message << '\n';
    }
}
