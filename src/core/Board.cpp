#include "chess/core/Board.h"
#include "chess/pieces/Bishop.h"
#include "chess/pieces/King.h"
#include "chess/pieces/Knight.h"
#include "chess/pieces/Pawn.h"
#include "chess/pieces/Queen.h"
#include "chess/pieces/Rook.h"
#include "chess/utils/Fen.h"

namespace chess
{
    Board::Board(const Board& other)
    {
        *this = other;
    }

    Board& Board::operator=(const Board& other)
    {
        if (this == &other)
        {
            return *this;
        }

        enPassantTarget_ = other.enPassantTarget_;
        for (int row = 0; row < 8; ++row)
        {
            for (int col = 0; col < 8; ++col)
            {
                const auto& piece = other.grid_[row][col];
                grid_[row][col] = piece ? piece->clone() : nullptr;
            }
        }
        return *this;
    }

    void Board::clear()
    {
        for (auto& row : grid_)
        {
            for (auto& square : row)
            {
                square.reset();
            }
        }
        enPassantTarget_ = Position();
    }

    void Board::setupSide(Color color, int backRow, int pawnRow)
    {
        auto& row = grid_[backRow];
        row[0] = std::make_unique<Rook>(color);
        row[1] = std::make_unique<Knight>(color);
        row[2] = std::make_unique<Bishop>(color);
        row[3] = std::make_unique<Queen>(color);
        row[4] = std::make_unique<King>(color);
        row[5] = std::make_unique<Bishop>(color);
        row[6] = std::make_unique<Knight>(color);
        row[7] = std::make_unique<Rook>(color);

        for (auto& square : grid_[pawnRow])
        {
            square = std::make_unique<Pawn>(color);
        }
    }

    void Board::setupStandardBoard()
    {
        clear();
        setupSide(Color::White, 0, 1);
        setupSide(Color::Black, 7, 6);
    }

    const Piece* Board::getPieceAt(const Position& pos) const
    {
        if (!pos.isValid())
        {
            return nullptr;
        }
        return grid_[pos.getRow()][pos.getCol()].get();
    }

    void Board::setPieceAt(const Position& pos, std::unique_ptr<Piece> piece)
    {
        if (pos.isValid())
        {
            grid_[pos.getRow()][pos.getCol()] = std::move(piece);
        }
    }

    const Position& Board::getEnPassantTarget() const
    {
        return enPassantTarget_;
    }

    void Board::setEnPassantTarget(const Position& pos)
    {
        enPassantTarget_ = pos;
    }

    std::unique_ptr<Piece> Board::movePiece(const Move& move)
    {
        bool coordinatesOnly = move.getType() == MoveType::Normal && move.getPromotion() == PieceType::None;
        for (const Move& legal : getLegalMovesFrom(move.getFrom()))
        {
            if (move == legal || (coordinatesOnly && move.getTo() == legal.getTo()))
            {
                return applyMove(legal);
            }
        }
        return nullptr;
    }

    std::unique_ptr<Piece> Board::applyMove(const Move& move)
    {
        const Position& from = move.getFrom();
        const Position& to = move.getTo();
        MoveType type = move.getType();
        auto& row = grid_[from.getRow()];
        auto& destination = grid_[to.getRow()][to.getCol()];

        int captureRow = type == MoveType::EnPassant ? from.getRow() : to.getRow();
        auto captured = std::move(grid_[captureRow][to.getCol()]);

        destination = std::move(row[from.getCol()]);
        if (type == MoveType::Promotion)
        {
            destination = Pawn::promote(destination->getColor(), move.getPromotion());
        }
        destination->setMoved(true);

        if (type == MoveType::CastleKingSide || type == MoveType::CastleQueenSide)
        {
            int corner = type == MoveType::CastleKingSide ? 7 : 0;
            int rookCol = type == MoveType::CastleKingSide ? 5 : 3;
            row[rookCol] = std::move(row[corner]);
            row[rookCol]->setMoved(true);
        }

        enPassantTarget_ = Position();
        if (type == MoveType::DoublePawnPush)
        {
            enPassantTarget_ = Position((from.getRow() + to.getRow()) / 2, from.getCol());
        }
        return captured;
    }

    Position Board::findKing(Color color) const
    {
        for (int row = 0; row < 8; ++row)
        {
            for (int col = 0; col < 8; ++col)
            {
                const Piece* piece = grid_[row][col].get();
                if (piece && piece->getColor() == color && piece->getType() == PieceType::King)
                {
                    return Position(row, col);
                }
            }
        }
        return Position();
    }

    bool Board::isSquareAttacked(const Position& target, Color byColor) const
    {
        if (!target.isValid())
        {
            return false;
        }
        for (int row = 0; row < 8; ++row)
        {
            for (int col = 0; col < 8; ++col)
            {
                const Piece* piece = grid_[row][col].get();
                if (piece && piece->getColor() == byColor && piece->attacks(Position(row, col), target, *this))
                {
                    return true;
                }
            }
        }
        return false;
    }

    bool Board::isInCheck(Color color) const
    {
        return isSquareAttacked(findKing(color), oppositeColor(color));
    }

    std::vector<Move> Board::getLegalMovesFrom(const Position& from) const
    {
        const Piece* piece = getPieceAt(from);
        if (!piece)
        {
            return {};
        }

        auto moves = piece->getPseudoLegalMoves(from, *this);
        for (auto it = moves.begin(); it != moves.end(); )
        {
            const Piece* target = getPieceAt(it->getTo());
            Board simulation = *this;
            simulation.applyMove(*it);
            if ((target && target->getType() == PieceType::King) || simulation.isInCheck(piece->getColor()))
            {
                it = moves.erase(it);
            }
            else
            {
                ++it;
            }
        }
        return moves;
    }

    std::vector<Move> Board::getLegalMoves(Color color) const
    {
        std::vector<Move> moves;
        for (int row = 0; row < 8; ++row)
        {
            for (int col = 0; col < 8; ++col)
            {
                const Piece* piece = grid_[row][col].get();
                if (piece && piece->getColor() == color)
                {
                    auto choices = getLegalMovesFrom(Position(row, col));
                    moves.insert(moves.end(), choices.begin(), choices.end());
                }
            }
        }
        return moves;
    }

    GameStatus Board::getGameStatus(Color sideToMove) const
    {
        return getGameStatus(sideToMove, getLegalMoves(sideToMove));
    }

    GameStatus Board::getGameStatus(Color sideToMove, const std::vector<Move>& legalMoves) const
    {
        bool inCheck = isInCheck(sideToMove);
        if (legalMoves.empty())
        {
            return inCheck ? GameStatus::Checkmate : GameStatus::Stalemate;
        }
        return inCheck ? GameStatus::Check : GameStatus::InProgress;
    }

    std::string Board::serialize() const
    {
        return writeFen(*this);
    }

    void Board::deserialize(const std::string& data)
    {
        *this = readFen(data);
    }
}
