#include "chess/core/Game.h"
#include <exception>
#include <fstream>

namespace chess
{
    Game::Game(
        std::unique_ptr<IPlayer> white,
        std::unique_ptr<IPlayer> black,
        std::unique_ptr<IRenderer> renderer)
        : whitePlayer_(std::move(white)),
          blackPlayer_(std::move(black)),
          renderer_(std::move(renderer))
    {
        board_.setupStandardBoard();
    }

    bool Game::saveGame(const std::string& filepath) const
    {
        std::ofstream out(filepath);
        if (!out.is_open())
        {
            return false;
        }
        out << (currentTurn_ == Color::White ? 'W' : 'B') << '\n';
        out << board_.serialize() << '\n';
        return out.good();
    }

    bool Game::loadGame(const std::string& filepath)
    {
        std::ifstream in(filepath);
        if (!in.is_open())
        {
            return false;
        }

        std::string turnStr;
        std::string fen;
        if (!(in >> turnStr >> fen))
        {
            return false;
        }

        if (turnStr != "W" && turnStr != "B")
        {
            return false;
        }

        Board loadedBoard;
        try
        {
            loadedBoard.deserialize(fen);
        }
        catch (const std::exception&)
        {
            return false;
        }

        board_ = std::move(loadedBoard);
        currentTurn_ = (turnStr == "W") ? Color::White : Color::Black;
        snapshots_.clear();
        return true;
    }

    void Game::run()
    {
        renderer_->renderMessage("Type moves like 'e2 e4' or 'e2e4'. Commands: help <sq>, undo, save [file], quit");

        while (true)
        {
            renderer_->renderBoard(board_);

            GameStatus status = board_.getGameStatus(currentTurn_);
            if (status == GameStatus::Checkmate)
            {
                Color winner = oppositeColor(currentTurn_);
                std::string winnerName = (winner == Color::White) ? whitePlayer_->getName() : blackPlayer_->getName();
                renderer_->renderMessage("Checkmate! " + winnerName + " wins!");
                break;
            }
            if (status == GameStatus::Stalemate)
            {
                renderer_->renderMessage("Stalemate! It is a draw.");
                break;
            }
            if (status == GameStatus::Check)
            {
                renderer_->renderMessage("Check!");
            }

            IPlayer* activePlayer = (currentTurn_ == Color::White) ? whitePlayer_.get() : blackPlayer_.get();
            std::vector<Move> legalMoves = board_.getLegalMoves(currentTurn_);
            PlayerAction action = activePlayer->getNextAction(board_, legalMoves);

            if (action.type == PlayerActionType::Quit)
            {
                renderer_->renderMessage("Game ended.");
                break;
            }

            if (action.type == PlayerActionType::Save)
            {
                if (saveGame(action.filename))
                {
                    renderer_->renderMessage("Game saved to " + action.filename);
                }
                else
                {
                    renderer_->renderMessage("Failed to save game to " + action.filename);
                }
                continue;
            }

            if (action.type == PlayerActionType::Undo)
            {
                if (snapshots_.empty())
                {
                    renderer_->renderMessage("Nothing to undo.");
                }
                else
                {
                    auto previous = snapshots_.pop();
                    board_ = std::move(previous.first);
                    currentTurn_ = previous.second;
                    renderer_->renderMessage("Move undone.");
                }
                continue;
            }

            snapshots_.push(std::make_pair(board_, currentTurn_));
            board_.movePiece(action.move);
            currentTurn_ = oppositeColor(currentTurn_);
        }
    }
}
