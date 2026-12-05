#ifndef CHESS_CORE_TYPES
#define CHESS_CORE_TYPES
namespace chess
{
    enum class Color
    {
        Black,
        White,
        None
    };

    enum class PieceType
    {
        Pawn,
        Rook,
        Queen,
        Knight,
        Bishop,
        King,
        None
    };

    enum class MoveType
    {
        Normal,
        DoublePawnPush,
        EnPassent,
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
        if (c == Color::Black)
        {
            return Color::White;
        }
        if (c == Color::White)
        {
            return Color::Black;
        }
        return Color::None;
    }
}
#endif
