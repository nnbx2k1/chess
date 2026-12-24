#ifndef CHESS_CORE_POSITION_H
#define CHESS_CORE_POSITION_H

#include <ostream>
#include <string>

namespace chess
{
    class Position
    {
    private:
        int row_{-1};
        int col_{-1};

    public:
        Position() = default;
        Position(int row, int col);

        int getRow() const;
        int getCol() const;
        bool isValid() const;
        std::string toAlgebraic() const;
        Position offset(int dRow, int dCol) const;

        bool operator==(const Position& other) const;
        bool operator!=(const Position& other) const;

        static Position fromAlgebraic(const std::string& str);
    };

    std::ostream& operator<<(std::ostream& os, const Position& pos);
}

#endif
