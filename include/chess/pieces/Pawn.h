#ifndef CHESS_PIECES_PAWN_H
#define CHESS_PIECES_PAWN_H

#include "chess/pieces/Piece.h"

namespace chess
{
    class Pawn : public Piece
    {
    private:
        void addMove(const Position& from, const Position& to, std::vector<Move>& moves) const;

    public:
        explicit Pawn(Color color);
        static std::unique_ptr<Piece> promote(Color color, PieceType type);

        char getSymbol() const override;
        std::unique_ptr<Piece> clone() const override;
        std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const override;
        bool attacks(const Position& from, const Position& target, const Board& board) const override;
    };
}

#endif
