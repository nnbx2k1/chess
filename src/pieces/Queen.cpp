#include "chess/pieces/Queen.h"
#include "chess/core/Board.h"

namespace chess
{
    Queen::Queen(Color color) : Piece(color, PieceType::Queen)
    {
    }

    char Queen::getSymbol() const
    {
        return (color_ == Color::White) ? 'Q' : 'q';
    }

    std::unique_ptr<Piece> Queen::clone() const
    {
        return std::make_unique<Queen>(*this);
    }

    std::vector<Move> Queen::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        const std::vector<std::pair<int, int>> directions = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1},
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
        };
        addSlidingMoves(from, board, directions, moves);
        return moves;
    }
}
