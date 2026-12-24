#include "chess/pieces/Piece.h"
#include "chess/core/Board.h"

namespace chess
{
    Piece::Piece(Color color, PieceType type) : color_(color), type_(type)
    {
    }

    Color Piece::getColor() const
    {
        return color_;
    }

    PieceType Piece::getType() const
    {
        return type_;
    }

    bool Piece::hasMoved() const
    {
        return hasMoved_;
    }

    void Piece::setMoved(bool moved)
    {
        hasMoved_ = moved;
    }

    bool Piece::attacks(const Position& from, const Position& target, const Board& board) const
    {
        for (const Move& move : getPseudoLegalMoves(from, board))
        {
            if (move.getTo() == target)
            {
                return true;
            }
        }
        return false;
    }

    void Piece::addSlidingMoves(
        const Position& from,
        const Board& board,
        const std::vector<std::pair<int, int>>& directions,
        std::vector<Move>& moves) const
    {
        for (const auto& dir : directions)
        {
            Position curr = from.offset(dir.first, dir.second);
            while (curr.isValid())
            {
                const Piece* target = board.getPieceAt(curr);
                if (target != nullptr && target->getColor() == color_)
                {
                    break;
                }
                moves.emplace_back(from, curr);
                if (target != nullptr)
                {
                    break;
                }
                curr = curr.offset(dir.first, dir.second);
            }
        }
    }
}
