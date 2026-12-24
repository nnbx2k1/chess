#ifndef CHESS_PLAYERS_IPLAYER_H
#define CHESS_PLAYERS_IPLAYER_H

#include <string>
#include <vector>
#include "chess/core/Move.h"
#include "chess/core/Types.h"

namespace chess
{
    class Board;

    enum class PlayerActionType
    {
        PlayMove,
        Undo,
        Save,
        Quit
    };

    struct PlayerAction
    {
        PlayerActionType type{PlayerActionType::PlayMove};
        Move move{};
        std::string filename{};
    };

    class IPlayer
    {
    public:
        virtual ~IPlayer() = default;
        virtual std::string getName() const = 0;
        virtual Color getColor() const = 0;
        virtual PlayerAction getNextAction(
            const Board& board,
            const std::vector<Move>& legalMoves) = 0;
    };
}

#endif
