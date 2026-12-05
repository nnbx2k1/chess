#ifndef CHESS_CORE_POSITION_H
#define CHESS_CORE_POSITION_H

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
        std::string toAlgerbaic() const;
        Position offset(int dRow, int dCol) const;

        bool operator==(const Position &other) const;
        bool operator!=(const Position &other) const;

        static Position fromAlgerbaic(const std::string &str);
    };
}

#endif  