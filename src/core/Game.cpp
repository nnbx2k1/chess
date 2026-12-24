#include "chess/core/Game.h"
#include "chess/utils/SavedPosition.h"
#include <algorithm>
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
            std::error_code error;
            std::filesystem::create_directories(path.parent_path(), error);
            if (error)
            {
                return false;
            }
        }

        std::ofstream out(filepath);
        if (!out)
        {
            return false;
        }

        SavedPosition(board_, currentTurn_).write(out, '\n');
        out << '\n' << snapshots_.size() << '\n';
        auto move = moveHistory_.begin();
        for (const auto& snapshot : snapshots_)
        {
            SavedPosition(snapshot.first, snapshot.second).write(out, ' ');
            out << ' ' << move->toString() << '\n';
            ++move;
        }
        out.flush();
        return out.good();
    }

    static bool findSavedMove(const Board& board, Color turn, const std::string& text, Move& move)
    {
        Position from = Position::fromAlgebraic(text.substr(0, 2));
        const Piece* piece = board.getPieceAt(from);
        if (!piece || piece->getColor() != turn)
        {
            return false;
        }
        for (const Move& choice : board.getLegalMovesFrom(from))
        {
            if (choice.toString() == text)
            {
                move = choice;
                return true;
            }
        }
        return false;
    }

    bool Game::loadGame(const std::string& filepath)
    {
        std::ifstream in(filepath);
        SavedPosition current;
        if (!current.read(in))
        {
            return false;
        }

        int count = 0;
        in >> std::ws;
        if (!in.eof() && (!(in >> count) || count < 0))
        {
            return false;
        }

        Board board;
        Color turn = Color::White;
        History<std::pair<Board, Color>> snapshots;
        History<Move> moves;
        if (count == 0 && !current.restore(board, turn))
        {
            return false;
        }

        for (int i = 0; i < count; ++i)
        {
            SavedPosition previous;
            std::string text;
            if (!previous.read(in) || !(in >> text))
            {
                return false;
            }
            if (i == 0 && !previous.restore(board, turn))
            {
                return false;
            }
            if (!previous.matches(board, turn))
            {
                return false;
            }

            Move move;
            if (!findSavedMove(board, turn, text, move))
            {
                return false;
            }
            snapshots.push({board, turn});
            moves.push(move);
            board.movePiece(move);
            turn = oppositeColor(turn);
        }

        in >> std::ws;
        if (!in.eof() || !current.matches(board, turn))
        {
            return false;
        }

        board_ = std::move(board);
        currentTurn_ = turn;
        snapshots_ = std::move(snapshots);
        moveHistory_ = std::move(moves);
        return true;
    }

    std::string Game::saveMessage(const std::string& path) const
    {
        if (saveGame(path))
        {
            return "Game saved to " + path;
        }
        return "Failed to save game to " + path;
    }

    void Game::playMove(const Move& move)
    {
        snapshots_.push({board_, currentTurn_});
        moveHistory_.push(move);
        board_.movePiece(move);
        currentTurn_ = oppositeColor(currentTurn_);
    }

    void Game::undo()
    {
        auto previous = snapshots_.pop();
        board_ = std::move(previous.first);
        currentTurn_ = previous.second;
        moveHistory_.pop();
    }

    bool Game::showTurn(GameStatus status, const std::string& message) const
    {
        const Move* lastMove = moveHistory_.empty() ? nullptr : &moveHistory_.peek();
        bool inCheck = status == GameStatus::Check || status == GameStatus::Checkmate;
        Position king = board_.findKing(currentTurn_);
        renderer_->renderBoard(board_, lastMove, inCheck ? &king : nullptr);
        if (!message.empty())
        {
            renderer_->renderMessage(message);
        }

        if (status == GameStatus::Checkmate)
        {
            const auto& winner = currentTurn_ == Color::White ? blackPlayer_ : whitePlayer_;
            renderer_->renderMessage("Checkmate! " + winner->getName() + " wins!");
            return true;
        }
        if (status == GameStatus::Stalemate)
        {
            renderer_->renderMessage("Stalemate! It is a draw.");
            return true;
        }
        if (status == GameStatus::Check)
        {
            renderer_->renderMessage("Check!");
        }
        return false;
    }

    void Game::run()
    {
        const std::string defaultSave = "save.fen";
        std::string message = "Commands: e2 e4, help <square>, undo, save [file], quit";

        while (true)
        {
            auto legalMoves = board_.getLegalMoves(currentTurn_);
            GameStatus status = board_.getGameStatus(currentTurn_, legalMoves);
            if (showTurn(status, message))
            {
                return;
            }
            message.clear();

            const auto& player = currentTurn_ == Color::White ? whitePlayer_ : blackPlayer_;
            PlayerAction action = player->getNextAction(board_, legalMoves);
            if (action.type == PlayerActionType::Quit)
            {
                renderer_->renderMessage(saveMessage(defaultSave));
                renderer_->renderMessage("Game ended.");
                return;
            }
            if (action.type == PlayerActionType::Save)
            {
                message = saveMessage(std::filesystem::path(action.filename).filename().string());
                continue;
            }
            if (action.type == PlayerActionType::Undo)
            {
                if (snapshots_.empty())
                {
                    message = "Nothing to undo.";
                    continue;
                }
                undo();
                message = "Move undone.";
            }
            else
            {
                if (std::find(legalMoves.begin(), legalMoves.end(), action.move) == legalMoves.end())
                {
                    message = "Illegal move, try again.";
                    continue;
                }
                playMove(action.move);
            }
            if (!saveGame(defaultSave))
            {
                message = "Failed to save game to " + defaultSave;
            }
        }
    }
}
