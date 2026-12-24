#ifndef CHESS_PIECES_QUEEN_H
#define CHESS_PIECES_QUEEN_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class Queen : public Piece
    {
    public:
        explicit Queen(Color color);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
    };
}

#endif
