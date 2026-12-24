#include "chess/pieces/Bishop.h"
#include "chess/core/Board.h"

namespace chess
{
    Bishop::Bishop(Color color) : Piece(color, PieceType::Bishop)
    {
    }

    char Bishop::getSymbol() const
    {
        return (color_ == Color::White) ? 'B' : 'b';
    }

    std::unique_ptr<Piece> Bishop::clone() const
    {
        return std::make_unique<Bishop>(*this);
    }

    std::vector<Move> Bishop::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        const std::vector<std::pair<int, int>> directions = {
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
        };
        addSlidingMoves(from, board, directions, moves);
        return moves;
    }
}
