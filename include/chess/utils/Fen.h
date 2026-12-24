#ifndef CHESS_UTILS_FEN_H
#define CHESS_UTILS_FEN_H

#include <string>

namespace chess
{
    class Board;

    std::string writeFen(const Board& board);
    Board readFen(const std::string& data);
}

#endif
