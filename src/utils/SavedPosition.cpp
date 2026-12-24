#include "chess/utils/SavedPosition.h"
#include "chess/core/Board.h"
#include <algorithm>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace chess
{
    SavedPosition::SavedPosition(const Board& board, Color turn)
        : turn_(turn), fen_(board.serialize())
    {
        const Position& target = board.getEnPassantTarget();
        if (target.isValid())
        {
            target_ = target.toAlgebraic();
        }
    }

    void SavedPosition::write(std::ostream& out, char separator) const
    {
        out << (turn_ == Color::White ? 'W' : 'B') << separator << fen_ << separator << target_;
    }

    bool SavedPosition::read(std::istream& in)
    {
        std::string turn;
        if (!(in >> turn >> fen_) || (turn != "W" && turn != "B"))
        {
            return false;
        }
        turn_ = turn == "W" ? Color::White : Color::Black;
        target_ = "-";
        in >> std::ws;
        if (!in.eof() && !(in >> target_))
        {
            return false;
        }
        return true;
    }

    bool SavedPosition::restore(Board& board, Color& turn) const
    {
        if (std::count(fen_.begin(), fen_.end(), 'K') != 1 ||
            std::count(fen_.begin(), fen_.end(), 'k') != 1)
        {
            return false;
        }

        Board loaded;
        try
        {
            loaded.deserialize(fen_);
        }
        catch (const std::invalid_argument&)
        {
            return false;
        }

        if (loaded.isInCheck(oppositeColor(turn_)))
        {
            return false;
        }

        if (target_ != "-")
        {
            Position target = Position::fromAlgebraic(target_);
            int row = turn_ == Color::White ? 5 : 2;
            int direction = turn_ == Color::White ? -1 : 1;
            const Piece* pawn = loaded.getPieceAt(target.offset(direction, 0));
            if (!target.isValid() || target.getRow() != row || loaded.getPieceAt(target) ||
                !pawn || pawn->getType() != PieceType::Pawn || pawn->getColor() == turn_)
            {
                return false;
            }
            loaded.setEnPassantTarget(target);
        }

        board = std::move(loaded);
        turn = turn_;
        return true;
    }

    bool SavedPosition::matches(const Board& board, Color turn) const
    {
        SavedPosition current(board, turn);
        return turn_ == current.turn_ && fen_ == current.fen_ && target_ == current.target_;
    }
}
