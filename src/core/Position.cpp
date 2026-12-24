#include "chess/core/Position.h"
#include <ostream>

namespace chess
{
    Position::Position(int row, int col) : row_(row), col_(col)
    {
    }

    int Position::getRow() const
    {
        return row_;
    }

    int Position::getCol() const
    {
        return col_;
    }

    bool Position::isValid() const
    {
        return row_ >= 0 && row_ < 8 && col_ >= 0 && col_ < 8;
    }

    std::string Position::toAlgebraic() const
    {
        if (!isValid())
        {
            return "invalid";
        }
        return std::string{static_cast<char>('a' + col_), static_cast<char>('1' + row_)};
    }

    Position Position::offset(int dRow, int dCol) const
    {
        return Position(row_ + dRow, col_ + dCol);
    }

    bool Position::operator==(const Position& other) const
    {
        return row_ == other.row_ && col_ == other.col_;
    }

    bool Position::operator!=(const Position& other) const
    {
        return !(*this == other);
    }

    Position Position::fromAlgebraic(const std::string& str)
    {
        if (str.size() != 2)
        {
            return Position(-1, -1);
        }

        int col = static_cast<int>(str[0] - 'a');
        int row = static_cast<int>(str[1] - '1');

        return Position(row, col);
    }

    std::ostream& operator<<(std::ostream& os, const Position& pos)
    {
        os << pos.toAlgebraic();
        return os;
    }
}
