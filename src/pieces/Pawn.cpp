#include "chess/pieces/Pawn.h"
#include "chess/core/Board.h"
#include "chess/pieces/Bishop.h"
#include "chess/pieces/Knight.h"
#include "chess/pieces/Queen.h"
#include "chess/pieces/Rook.h"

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

    bool Pawn::attacks(const Position& from, const Position& target, const Board&) const
    {
        int direction = color_ == Color::White ? 1 : -1;
        return from.offset(direction, -1) == target || from.offset(direction, 1) == target;
    }

    std::unique_ptr<Piece> Pawn::promote(Color color, PieceType type)
    {
        switch (type)
        {
        case PieceType::Rook:
            return std::make_unique<Rook>(color);
        case PieceType::Bishop:
            return std::make_unique<Bishop>(color);
        case PieceType::Knight:
            return std::make_unique<Knight>(color);
        default:
            return std::make_unique<Queen>(color);
        }
    }

    void Pawn::addMove(const Position& from, const Position& to, std::vector<Move>& moves) const
    {
        int lastRow = color_ == Color::White ? 7 : 0;
        if (to.getRow() != lastRow)
        {
            moves.emplace_back(from, to);
            return;
        }

        for (PieceType type : {PieceType::Queen, PieceType::Rook, PieceType::Bishop, PieceType::Knight})
        {
            moves.emplace_back(from, to, MoveType::Promotion, type);
        }
    }

    std::vector<Move> Pawn::getPseudoLegalMoves(const Position& from, const Board& board) const
    {
        std::vector<Move> moves;
        int direction = color_ == Color::White ? 1 : -1;
        int startRow = color_ == Color::White ? 1 : 6;

        Position oneStep = from.offset(direction, 0);
        if (oneStep.isValid() && board.getPieceAt(oneStep) == nullptr)
        {
            addMove(from, oneStep, moves);
            Position twoSteps = from.offset(2 * direction, 0);
            if (from.getRow() == startRow && board.getPieceAt(twoSteps) == nullptr)
            {
                moves.emplace_back(from, twoSteps, MoveType::DoublePawnPush);
            }
        }

        for (int side : {-1, 1})
        {
            Position to = from.offset(direction, side);
            if (!to.isValid())
            {
                continue;
            }

            const Piece* target = board.getPieceAt(to);
            if (target != nullptr && target->getColor() != color_)
            {
                addMove(from, to, moves);
            }
            else if (target == nullptr && to == board.getEnPassantTarget())
            {
                const Piece* pawn = board.getPieceAt(from.offset(0, side));
                int captureRow = color_ == Color::White ? 4 : 3;
                if (from.getRow() == captureRow && pawn != nullptr &&
                    pawn->getType() == PieceType::Pawn && pawn->getColor() != color_)
                {
                    moves.emplace_back(from, to, MoveType::EnPassant);
                }
            }
        }
        return moves;
    }
}
