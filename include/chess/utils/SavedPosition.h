#ifndef CHESS_UTILS_SAVEDPOSITION_H
#define CHESS_UTILS_SAVEDPOSITION_H

#include <iosfwd>
#include <string>
#include "chess/core/Types.h"

namespace chess
{
    class Board;

    class SavedPosition
    {
    private:
        Color turn_{Color::White};
        std::string fen_;
        std::string target_{"-"};

    public:
        SavedPosition() = default;
        SavedPosition(const Board& board, Color turn);

        void write(std::ostream& out, char separator) const;
        bool read(std::istream& in);
        bool restore(Board& board, Color& turn) const;
        bool matches(const Board& board, Color turn) const;
    };
}

#endif
