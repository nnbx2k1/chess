#ifndef CHESS_UI_IRENDERER_H
#define CHESS_UI_IRENDERER_H

#include <string>

namespace chess
{
    class Board;
    class Move;
    class Position;

    class IRenderer
    {
    public:
        virtual ~IRenderer() = default;
        virtual void renderBoard(
            const Board& board,
            const Move* lastMove = nullptr,
            const Position* checkedKing = nullptr) const = 0;
        virtual void renderMessage(const std::string& message) const = 0;
    };
}

#endif
