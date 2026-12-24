#ifndef CHESS_PIECES_PAWN_H
#define CHESS_PIECES_PAWN_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class Pawn : public Piece
    {
    public:
        explicit Pawn(Color color);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
    };
}

#endif
