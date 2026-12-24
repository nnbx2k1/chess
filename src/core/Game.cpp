#include "chess/core/Game.h"
#include <exception>
#include <filesystem>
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
        std::filesystem::path path(filepath);
        if (path.has_parent_path())
        {
            std::error_code ec;
            std::filesystem::create_directories(path.parent_path(), ec);
            if (ec)
            {
                return false;
            }
        }

        std::ofstream out(filepath);
        if (!out.is_open())
        {
            return false;
        }

        const Position& ep = board_.getEnPassantTarget();
        out << (currentTurn_ == Color::White ? 'W' : 'B') << '\n';
        out << board_.serialize() << '\n';
        out << (ep.isValid() ? ep.toAlgebraic() : "-") << '\n';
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

        std::string epStr;
        if (in >> epStr && epStr != "-")
        {
            Position ep = Position::fromAlgebraic(epStr);
            if (ep.isValid())
            {
                loadedBoard.setEnPassantTarget(ep);
            }
        }

        board_ = std::move(loadedBoard);
        currentTurn_ = (turnStr == "W") ? Color::White : Color::Black;
        snapshots_.clear();
        return true;
    }

    void Game::run()
    {
        const std::string defaultSave = "saves/save.fen";
        History<Move> moveHistory;
        std::string statusMessage = "Commands: <from> <to> [q|r|b|n], help <sq>, undo, save, quit (auto-saves to saves/save.fen)";

        while (true)
        {
            GameStatus status = board_.getGameStatus(currentTurn_);
            const Move* lastMovePtr = moveHistory.empty() ? nullptr : &moveHistory.peek();
            Position checkedKingPos;
            const Position* checkedKingPtr = nullptr;

            if (status == GameStatus::Check || status == GameStatus::Checkmate)
            {
                checkedKingPos = board_.findKing(currentTurn_);
                if (checkedKingPos.isValid())
                {
                    checkedKingPtr = &checkedKingPos;
                }
            }

            renderer_->renderBoard(board_, lastMovePtr, checkedKingPtr);

            if (!statusMessage.empty())
            {
                renderer_->renderMessage(statusMessage);
                statusMessage.clear();
            }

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
                saveGame(defaultSave);
                renderer_->renderMessage("Game saved to " + defaultSave);
                renderer_->renderMessage("Game ended.");
                break;
            }

            if (action.type == PlayerActionType::Save)
            {
                if (saveGame(defaultSave))
                {
                    statusMessage = "Game saved to " + defaultSave;
                }
                else
                {
                    statusMessage = "Failed to save game to " + defaultSave;
                }
                continue;
            }

            if (action.type == PlayerActionType::Undo)
            {
                if (snapshots_.empty())
                {
                    statusMessage = "Nothing to undo.";
                }
                else
                {
                    auto previous = snapshots_.pop();
                    board_ = std::move(previous.first);
                    currentTurn_ = previous.second;
                    if (!moveHistory.empty())
                    {
                        moveHistory.pop();
                    }
                    saveGame(defaultSave);
                    statusMessage = "Move undone.";
                }
                continue;
            }

            snapshots_.push(std::make_pair(board_, currentTurn_));
            moveHistory.push(action.move);
            board_.movePiece(action.move);
            currentTurn_ = oppositeColor(currentTurn_);
            saveGame(defaultSave);
        }
    }
}
