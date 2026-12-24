#ifndef CHESS_UI_CONSOLERENDERER_H
#define CHESS_UI_CONSOLERENDERER_H

#include "chess/ui/IRenderer.h"

namespace chess
{
    class ConsoleRenderer : public IRenderer
    {
    public:
        void renderBoard(
            const Board& board,
            const Move* lastMove = nullptr,
            const Position* checkedKing = nullptr) const override;
        void renderMessage(const std::string& message) const override;
    };
}

#endif
