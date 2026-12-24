#ifndef CHESS_PIECES_PIECE_H
#define CHESS_PIECES_PIECE_H

#include <memory>
#include <utility>
#include <vector>
#include "chess/core/Move.h"
#include "chess/core/Position.h"
#include "chess/core/Types.h"

namespace chess
{
    class Board;

    class Piece
    {
    protected:
        Color color_;
        PieceType type_;
        bool hasMoved_{false};

        void addSlidingMoves(
            const Position& from,
            const Board& board,
            const std::vector<std::pair<int, int>>& directions,
            std::vector<Move>& moves) const;

    public:
        Piece(Color color, PieceType type);
        virtual ~Piece() = default;

        Color getColor() const;
        PieceType getType() const;
        bool hasMoved() const;
        void setMoved(bool moved);

        virtual char getSymbol() const = 0;
        virtual std::unique_ptr<Piece> clone() const = 0;
        virtual std::vector<Move> getPseudoLegalMoves(const Position& from, const Board& board) const = 0;
        virtual bool attacks(const Position& from, const Position& target, const Board& board) const;
    };
}

#endif
