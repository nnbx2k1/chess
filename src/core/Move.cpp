#include "chess/core/Move.h"

namespace chess
{
    Move::Move(const Position& from, const Position& to, MoveType type, PieceType promotion)
        : from_(from), to_(to), type_(type), promotion_(promotion)
    {
    }

    const Position& Move::getFrom() const
    {
        return from_;
    }

    const Position& Move::getTo() const
    {
        return to_;
    }

    MoveType Move::getType() const
    {
        return type_;
    }

    PieceType Move::getPromotion() const
    {
        return promotion_;
    }

    std::string Move::toString() const
    {
        std::string result = from_.toAlgebraic() + to_.toAlgebraic();
        if (type_ == MoveType::Promotion)
        {
            switch (promotion_)
            {
            case PieceType::Queen:
                result += 'q';
                break;
            case PieceType::Rook:
                result += 'r';
                break;
            case PieceType::Bishop:
                result += 'b';
                break;
            case PieceType::Knight:
                result += 'n';
                break;
            default:
                break;
            }
        }
        return result;
    }

    bool Move::operator==(const Move& other) const
    {
        return from_ == other.from_ && to_ == other.to_ && type_ == other.type_ && promotion_ == other.promotion_;
    }
}
