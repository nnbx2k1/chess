#include "chess/pieces/Rook.h"
#include "chess/core/Board.h"

namespace chess
{
    Rook::Rook(Color color) : Piece(color, PieceType::Rook)
    {
    }

    char Rook::getSymbol() const
    {
        return (color_ == Color::White) ? 'R' : 'r';
    }

    std::unique_ptr<Piece> Rook::clone() const
    {
        return std::make_unique<Rook>(*this);
    }

    std::vector<Move> Rook::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        const std::vector<std::pair<int, int>> directions = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1}
        };
        addSlidingMoves(from, board, directions, moves);
        return moves;
    }
}
