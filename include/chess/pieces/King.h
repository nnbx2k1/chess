#ifndef CHESS_PIECES_KING_H
#define CHESS_PIECES_KING_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class King : public Piece
    {
    private:
        bool canCastle(const Board& board, const Position& from, int rookCol) const;

    public:
        explicit King(Color color);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
        bool attacks(const Position& from, const Position& target, const Board& board) const override;
    };
}

#endif
