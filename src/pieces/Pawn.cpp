#include "chess/pieces/Pawn.h"
#include "chess/core/Board.h"

namespace chess
{
    Pawn::Pawn(Color color) : Piece(color, PieceType::Pawn)
    {
    }

    char Pawn::getSymbol() const
    {
        return (color_ == Color::White) ? 'P' : 'p';
    }

    std::unique_ptr<Piece> Pawn::clone() const
    {
        return std::make_unique<Pawn>(*this);
    }

    static void addPromotionMoves(const Position& from, const Position& to, std::vector<Move>& moves)
    {
        moves.emplace_back(from, to, MoveType::Promotion, PieceType::Queen);
        moves.emplace_back(from, to, MoveType::Promotion, PieceType::Rook);
        moves.emplace_back(from, to, MoveType::Promotion, PieceType::Bishop);
        moves.emplace_back(from, to, MoveType::Promotion, PieceType::Knight);
    }

    std::vector<Move> Pawn::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        int dir = (color_ == Color::White) ? 1 : -1;
        int startRow = (color_ == Color::White) ? 1 : 6;
        int promoRow = (color_ == Color::White) ? 7 : 0;

        Position oneStep = from.offset(dir, 0);
        if (oneStep.isValid() && board.getPieceAt(oneStep) == nullptr)
        {
            if (oneStep.getRow() == promoRow)
            {
                addPromotionMoves(from, oneStep, moves);
            }
            else
            {
                moves.emplace_back(from, oneStep);
            }

            if (from.getRow() == startRow)
            {
                Position twoStep = from.offset(2 * dir, 0);
                if (twoStep.isValid() && board.getPieceAt(twoStep) == nullptr)
                {
                    moves.emplace_back(from, twoStep, MoveType::DoublePawnPush);
                }
            }
        }

        const int captureCols[2] = {-1, 1};
        const Position& epTarget = board.getEnPassantTarget();

        for (int i = 0; i < 2; ++i)
        {
            Position diag = from.offset(dir, captureCols[i]);
            if (!diag.isValid())
            {
                continue;
            }

            const Piece* target = board.getPieceAt(diag);
            if (target != nullptr && target->getColor() != color_)
            {
                if (diag.getRow() == promoRow)
                {
                    addPromotionMoves(from, diag, moves);
                }
                else
                {
                    moves.emplace_back(from, diag);
                }
            }
            else if (epTarget.isValid() && diag == epTarget)
            {
                moves.emplace_back(from, diag, MoveType::EnPassant);
            }
        }

        return moves;
    }
}
