#ifndef CHESS_PLAYERS_HUMANPLAYER_H
#define CHESS_PLAYERS_HUMANPLAYER_H

#include <iostream>
#include <string>
#include "chess/players/IPlayer.h"

namespace chess
{
    class HumanPlayer : public IPlayer
    {
    private:
        std::string name_;
        Color color_;
        std::istream& input_;

    public:
        HumanPlayer(const std::string& name, Color color, std::istream& input = std::cin);

        std::string getName() const override;
        Color getColor() const override;
        PlayerAction getNextAction(
            const Board& board,
            const std::vector<Move>& legalMoves) override;
    };
}

#endif
