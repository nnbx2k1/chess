#ifndef CHESS_PIECES_BISHOP_H
#define CHESS_PIECES_BISHOP_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class Bishop : public Piece
    {
    public:
        explicit Bishop(Color color);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
    };
}

#endif
