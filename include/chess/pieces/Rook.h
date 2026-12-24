#ifndef CHESS_PIECES_ROOK_H
#define CHESS_PIECES_ROOK_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class Rook : public Piece
    {
    public:
        explicit Rook(Color color);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
    };
}

#endif
