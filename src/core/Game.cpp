#include "chess/core/Game.h"
#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>

namespace chess
{
    static Move parseSavedMove(const std::string& str)
    {
        if (str.size() != 4 && str.size() != 5)
        {
            return Move{};
        }

        Position from = Position::fromAlgebraic(str.substr(0, 2));
        Position to = Position::fromAlgebraic(str.substr(2, 2));

        if (str.size() == 5)
        {
            PieceType promo = PieceType::Queen;
            switch (str[4])
            {
            case 'r':
                promo = PieceType::Rook;
                break;
            case 'b':
                promo = PieceType::Bishop;
                break;
            case 'n':
                promo = PieceType::Knight;
                break;
            case 'q':
            default:
                promo = PieceType::Queen;
                break;
            }
            return Move(from, to, MoveType::Promotion, promo);
        }

        return Move(from, to);
    }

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
        out << snapshots_.size() << '\n';

        auto moveIt = moveHistory_.begin();
        for (const auto& snap : snapshots_)
        {
            const Position& snapEp = snap.first.getEnPassantTarget();
            std::string moveStr = "-";
            if (moveIt != moveHistory_.end())
            {
                moveStr = moveIt->toString();
                ++moveIt;
            }
            out << (snap.second == Color::White ? 'W' : 'B') << ' '
                << snap.first.serialize() << ' '
                << (snapEp.isValid() ? snapEp.toAlgebraic() : "-") << ' '
                << moveStr << '\n';
        }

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

        History<std::pair<Board, Color>> loadedSnapshots;
        History<Move> loadedMoves;
        std::size_t historyCount = 0;

        if (in >> historyCount)
        {
            for (std::size_t i = 0; i < historyCount; ++i)
            {
                std::string snapTurn;
                std::string snapFen;
                std::string snapEpStr;
                std::string moveStr;

                if (!(in >> snapTurn >> snapFen >> snapEpStr >> moveStr))
                {
                    return false;
                }
                if (snapTurn != "W" && snapTurn != "B")
                {
                    return false;
                }

                Board snapBoard;
                try
                {
                    snapBoard.deserialize(snapFen);
                }
                catch (const std::exception&)
                {
                    return false;
                }

                if (snapEpStr != "-")
                {
                    Position snapEp = Position::fromAlgebraic(snapEpStr);
                    if (snapEp.isValid())
                    {
                        snapBoard.setEnPassantTarget(snapEp);
                    }
                }

                Color snapColor = (snapTurn == "W") ? Color::White : Color::Black;
                loadedSnapshots.push(std::make_pair(std::move(snapBoard), snapColor));

                if (moveStr != "-")
                {
                    Move parsedMove = parseSavedMove(moveStr);
                    if (!parsedMove.getFrom().isValid() || !parsedMove.getTo().isValid())
                    {
                        return false;
                    }
                    loadedMoves.push(parsedMove);
                }
            }
        }

        board_ = std::move(loadedBoard);
        currentTurn_ = (turnStr == "W") ? Color::White : Color::Black;
        snapshots_ = std::move(loadedSnapshots);
        moveHistory_ = std::move(loadedMoves);
        return true;
    }

    void Game::run()
    {
        const std::string defaultSave = "saves/save.fen";
        std::string statusMessage = "Commands: <from> <to> [q|r|b|n], help <sq>, undo, save, quit (auto-saves to saves/save.fen)";

        while (true)
        {
            GameStatus status = board_.getGameStatus(currentTurn_);
            const Move* lastMovePtr = moveHistory_.empty() ? nullptr : &moveHistory_.peek();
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
                    if (!moveHistory_.empty())
                    {
                        moveHistory_.pop();
                    }
                    saveGame(defaultSave);
                    statusMessage = "Move undone.";
                }
                continue;
            }

            snapshots_.push(std::make_pair(board_, currentTurn_));
            moveHistory_.push(action.move);
            board_.movePiece(action.move);
            currentTurn_ = oppositeColor(currentTurn_);
            saveGame(defaultSave);
        }
    }
}
