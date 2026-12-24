#ifndef CHESS_CORE_MOVE_H
#define CHESS_CORE_MOVE_H

#include <string>
#include "chess/core/Position.h"
#include "chess/core/Types.h"

namespace chess
{
    class Move
    {
    private:
        Position from_;
        Position to_;
        MoveType type_{MoveType::Normal};
        PieceType promotion_{PieceType::None};

    public:
        Move() = default;
        Move(const Position& from, const Position& to, MoveType type = MoveType::Normal, PieceType promotion = PieceType::None);

        const Position& getFrom() const;
        const Position& getTo() const;
        MoveType getType() const;
        PieceType getPromotion() const;

        std::string toString() const;
        bool operator==(const Move& other) const;
    };
}

#endif
