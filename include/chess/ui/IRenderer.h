#ifndef CHESS_UI_IRENDERER_H
#define CHESS_UI_IRENDERER_H

#include <string>

namespace chess
{
    class Board;

    class IRenderer
    {
    public:
        virtual ~IRenderer() = default;
        virtual void renderBoard(const Board& board) const = 0;
        virtual void renderMessage(const std::string& message) const = 0;
    };
}

#endif
