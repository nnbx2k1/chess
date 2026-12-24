#ifndef CHESS_CORE_TYPES_H
#define CHESS_CORE_TYPES_H

namespace chess
{
    enum class Color
    {
        White,
        Black,
        None
    };

    enum class PieceType
    {
        Pawn,
        Rook,
        Knight,
        Bishop,
        Queen,
        King,
        None
    };

    enum class MoveType
    {
        Normal,
        DoublePawnPush,
        EnPassant,
        CastleKingSide,
        CastleQueenSide,
        Promotion
    };

    enum class GameStatus
    {
        InProgress,
        Check,
        Checkmate,
        Stalemate
    };

    inline Color oppositeColor(Color c)
    {
        if (c == Color::White)
        {
            return Color::Black;
        }
        if (c == Color::Black)
        {
            return Color::White;
        }
        return Color::None;
    }
}

#endif
