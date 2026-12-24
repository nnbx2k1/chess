#ifndef CHESS_CORE_GAME_H
#define CHESS_CORE_GAME_H

#include <memory>
#include <string>
#include <utility>
#include "chess/core/Board.h"
#include "chess/core/Types.h"
#include "chess/players/IPlayer.h"
#include "chess/ui/IRenderer.h"
#include "chess/utils/History.h"

namespace chess
{
    class Game
    {
    private:
        Board board_;
        std::unique_ptr<IPlayer> whitePlayer_;
        std::unique_ptr<IPlayer> blackPlayer_;
        std::unique_ptr<IRenderer> renderer_;
        Color currentTurn_{Color::White};
        History<std::pair<Board, Color>> snapshots_;
        History<Move> moveHistory_;

        void playMove(const Move& move);
        void undo();
        bool showTurn(GameStatus status, const std::string& message) const;
        std::string saveMessage(const std::string& path) const;

    public:
        Game(
            std::unique_ptr<IPlayer> white,
            std::unique_ptr<IPlayer> black,
            std::unique_ptr<IRenderer> renderer);

        bool saveGame(const std::string& filepath = "save.fen") const;
        bool loadGame(const std::string& filepath = "save.fen");
        void run();
    };
}

#endif
