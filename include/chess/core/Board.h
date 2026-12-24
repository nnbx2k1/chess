#ifndef CHESS_CORE_BOARD_H
#define CHESS_CORE_BOARD_H

#include <array>
#include <memory>
#include <string>
#include <vector>
#include "chess/core/Move.h"
#include "chess/core/Position.h"
#include "chess/core/Types.h"
#include "chess/pieces/Piece.h"
#include "chess/utils/ISerializable.h"

namespace chess
{
    class Board : public ISerializable
    {
    private:
        std::array<std::array<std::unique_ptr<Piece>, 8>, 8> grid_;
        Position enPassantTarget_{-1, -1};

        void setupSide(Color color, int backRow, int pawnRow);
        std::unique_ptr<Piece> applyMove(const Move& move);

    public:
        Board() = default;
        ~Board() override = default;

        Board(const Board& other);
        Board& operator=(const Board& other);
        Board(Board&&) noexcept = default;
        Board& operator=(Board&&) noexcept = default;

        void clear();
        void setupStandardBoard();

        const Piece* getPieceAt(const Position& pos) const;
        void setPieceAt(const Position& pos, std::unique_ptr<Piece> piece);
        std::unique_ptr<Piece> movePiece(const Move& move);

        const Position& getEnPassantTarget() const;
        void setEnPassantTarget(const Position& pos);

        Position findKing(Color color) const;
        bool isSquareAttacked(const Position& target, Color byColor) const;
        bool isInCheck(Color color) const;

        std::vector<Move> getLegalMovesFrom(const Position& from) const;
        std::vector<Move> getLegalMoves(Color color) const;
        GameStatus getGameStatus(Color sideToMove) const;
        GameStatus getGameStatus(Color sideToMove, const std::vector<Move>& legalMoves) const;

        std::string serialize() const override;
        void deserialize(const std::string& data) override;
    };
}

#endif
