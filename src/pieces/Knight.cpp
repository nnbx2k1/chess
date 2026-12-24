#include "chess/pieces/Knight.h"
#include "chess/core/Board.h"

namespace chess
{
    Knight::Knight(Color color) : Piece(color, PieceType::Knight)
    {
    }

    char Knight::getSymbol() const
    {
        return (color_ == Color::White) ? 'N' : 'n';
    }

    std::unique_ptr<Piece> Knight::clone() const
    {
        return std::make_unique<Knight>(*this);
    }

    std::vector<Move> Knight::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        const int offsets[8][2] = {
            {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
            {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
        };

        for (int i = 0; i < 8; ++i)
        {
            Position to = from.offset(offsets[i][0], offsets[i][1]);
            if (!to.isValid())
            {
                continue;
            }
            const Piece* target = board.getPieceAt(to);
            if (target == nullptr || target->getColor() != color_)
            {
                moves.emplace_back(from, to);
            }
        }

        return moves;
    }
}
