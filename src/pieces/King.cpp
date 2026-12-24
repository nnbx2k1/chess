#include "chess/pieces/King.h"
#include "chess/core/Board.h"
#include "chess/pieces/Rook.h"
#include <cstdlib>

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

    bool King::attacks(const Position& from, const Position& target, const Board&) const
    {
        int rows = std::abs(target.getRow() - from.getRow());
        int cols = std::abs(target.getCol() - from.getCol());
        return from != target && rows <= 1 && cols <= 1;
    }

    bool King::canCastle(const Board& board, const Position& from, int rookCol) const
    {
        Position corner(from.getRow(), rookCol);
        const Rook* rook = dynamic_cast<const Rook*>(board.getPieceAt(corner));
        if (rook == nullptr || rook->getColor() != color_ || rook->hasMoved())
        {
            return false;
        }

        int step = rookCol == 7 ? 1 : -1;
        for (int col = from.getCol() + step; col != rookCol; col += step)
        {
            if (board.getPieceAt(Position(from.getRow(), col)) != nullptr)
            {
                return false;
            }
        }

        Color enemy = oppositeColor(color_);
        return !board.isSquareAttacked(from.offset(0, step), enemy) &&
               !board.isSquareAttacked(from.offset(0, 2 * step), enemy);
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

        int homeRow = color_ == Color::White ? 0 : 7;
        if (hasMoved_ || from != Position(homeRow, 4) || board.isSquareAttacked(from, oppositeColor(color_)))
        {
            return moves;
        }

        if (canCastle(board, from, 7))
        {
            moves.emplace_back(from, Position(homeRow, 6), MoveType::CastleKingSide);
        }
        if (canCastle(board, from, 0))
        {
            moves.emplace_back(from, Position(homeRow, 2), MoveType::CastleQueenSide);
        }
        return moves;
    }
}
