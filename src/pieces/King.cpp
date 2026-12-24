#include "chess/pieces/King.h"
#include "chess/core/Board.h"
#include "chess/pieces/Rook.h"

namespace chess
{
    King::King(Color color) : Piece(color, PieceType::King)
    {
    }

    char King::getSymbol() const
    {
        return (color_ == Color::White) ? 'K' : 'k';
    }

    std::unique_ptr<Piece> King::clone() const
    {
        return std::make_unique<King>(*this);
    }

    std::vector<Move> King::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        const int offsets[8][2] = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1},
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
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

        int homeRow = (color_ == Color::White) ? 0 : 7;
        Color enemy = oppositeColor(color_);

        if (!hasMoved_ && from.getRow() == homeRow && from.getCol() == 4 && !board.isSquareAttacked(from, enemy))
        {
            Position kingRookPos(homeRow, 7);
            const Rook* kingRook = dynamic_cast<const Rook*>(board.getPieceAt(kingRookPos));
            if (kingRook != nullptr && kingRook->getColor() == color_ && !kingRook->hasMoved())
            {
                Position f(homeRow, 5);
                Position g(homeRow, 6);
                if (board.getPieceAt(f) == nullptr &&
                    board.getPieceAt(g) == nullptr &&
                    !board.isSquareAttacked(f, enemy) &&
                    !board.isSquareAttacked(g, enemy))
                {
                    moves.emplace_back(from, g, MoveType::CastleKingSide);
                }
            }

            Position queenRookPos(homeRow, 0);
            const Rook* queenRook = dynamic_cast<const Rook*>(board.getPieceAt(queenRookPos));
            if (queenRook != nullptr && queenRook->getColor() == color_ && !queenRook->hasMoved())
            {
                Position b(homeRow, 1);
                Position c(homeRow, 2);
                Position d(homeRow, 3);
                if (board.getPieceAt(b) == nullptr &&
                    board.getPieceAt(c) == nullptr &&
                    board.getPieceAt(d) == nullptr &&
                    !board.isSquareAttacked(d, enemy) &&
                    !board.isSquareAttacked(c, enemy))
                {
                    moves.emplace_back(from, c, MoveType::CastleQueenSide);
                }
            }
        }

        return moves;
    }
}
