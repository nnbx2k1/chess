#ifndef CHESS_PIECES_KNIGHT_H
#define CHESS_PIECES_KNIGHT_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class Knight : public Piece
    {
    public:
        explicit Knight(Color color);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
    };
}

#endif
