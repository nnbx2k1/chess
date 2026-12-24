#include "chess/core/Board.h"
#include <cctype>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include "chess/pieces/Bishop.h"
#include "chess/pieces/King.h"
#include "chess/pieces/Knight.h"
#include "chess/pieces/Pawn.h"
#include "chess/pieces/Queen.h"
#include "chess/pieces/Rook.h"

namespace chess
{
    static std::unique_ptr<Piece> createPieceFromChar(char ch)
    {
        Color color = std::isupper(static_cast<unsigned char>(ch)) ? Color::White : Color::Black;
        char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

        switch (lower)
        {
        case 'p':
            return std::make_unique<Pawn>(color);
        case 'r':
            return std::make_unique<Rook>(color);
        case 'n':
            return std::make_unique<Knight>(color);
        case 'b':
            return std::make_unique<Bishop>(color);
        case 'q':
            return std::make_unique<Queen>(color);
        case 'k':
            return std::make_unique<King>(color);
        default:
            return nullptr;
        }
    }

    Board::Board(const Board& other) : enPassantTarget_(other.enPassantTarget_)
    {
        for (int r = 0; r < 8; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                if (other.grid_[r][c] != nullptr)
                {
                    grid_[r][c] = other.grid_[r][c]->clone();
                }
            }
        }
    }

    Board& Board::operator=(const Board& other)
    {
        if (this == &other)
        {
            return *this;
        }

        enPassantTarget_ = other.enPassantTarget_;
        for (int r = 0; r < 8; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                if (other.grid_[r][c] != nullptr)
                {
                    grid_[r][c] = other.grid_[r][c]->clone();
                }
                else
                {
                    grid_[r][c].reset();
                }
            }
        }

        return *this;
    }

    void Board::clear()
    {
        for (int r = 0; r < 8; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                grid_[r][c].reset();
            }
        }
        enPassantTarget_ = Position(-1, -1);
    }

    void Board::setupStandardBoard()
    {
        clear();

        grid_[0][0] = std::make_unique<Rook>(Color::White);
        grid_[0][1] = std::make_unique<Knight>(Color::White);
        grid_[0][2] = std::make_unique<Bishop>(Color::White);
        grid_[0][3] = std::make_unique<Queen>(Color::White);
        grid_[0][4] = std::make_unique<King>(Color::White);
        grid_[0][5] = std::make_unique<Bishop>(Color::White);
        grid_[0][6] = std::make_unique<Knight>(Color::White);
        grid_[0][7] = std::make_unique<Rook>(Color::White);

        grid_[7][0] = std::make_unique<Rook>(Color::Black);
        grid_[7][1] = std::make_unique<Knight>(Color::Black);
        grid_[7][2] = std::make_unique<Bishop>(Color::Black);
        grid_[7][3] = std::make_unique<Queen>(Color::Black);
        grid_[7][4] = std::make_unique<King>(Color::Black);
        grid_[7][5] = std::make_unique<Bishop>(Color::Black);
        grid_[7][6] = std::make_unique<Knight>(Color::Black);
        grid_[7][7] = std::make_unique<Rook>(Color::Black);

        for (int c = 0; c < 8; ++c)
        {
            grid_[1][c] = std::make_unique<Pawn>(Color::White);
            grid_[6][c] = std::make_unique<Pawn>(Color::Black);
        }
    }

    const Piece* Board::getPieceAt(const Position& pos) const
    {
        if (!pos.isValid())
        {
            return nullptr;
        }
        return grid_[pos.getRow()][pos.getCol()].get();
    }

    void Board::setPieceAt(const Position& pos, std::unique_ptr<Piece> piece)
    {
        if (!pos.isValid())
        {
            return;
        }
        grid_[pos.getRow()][pos.getCol()] = std::move(piece);
    }

    std::unique_ptr<Piece> Board::movePiece(const Move& move)
    {
        const Position& from = move.getFrom();
        const Position& to = move.getTo();

        if (!from.isValid() || !to.isValid())
        {
            return nullptr;
        }

        int fromR = from.getRow();
        int fromC = from.getCol();
        int toR = to.getRow();
        int toC = to.getCol();

        if (grid_[fromR][fromC] == nullptr)
        {
            return nullptr;
        }

        std::unique_ptr<Piece> captured;

        if (move.getType() == MoveType::EnPassant)
        {
            captured = std::move(grid_[fromR][toC]);
        }
        else
        {
            captured = std::move(grid_[toR][toC]);
        }

        grid_[toR][toC] = std::move(grid_[fromR][fromC]);
        grid_[toR][toC]->setMoved(true);

        if (move.getType() == MoveType::CastleKingSide)
        {
            grid_[fromR][5] = std::move(grid_[fromR][7]);
            if (grid_[fromR][5] != nullptr)
            {
                grid_[fromR][5]->setMoved(true);
            }
        }
        else if (move.getType() == MoveType::CastleQueenSide)
        {
            grid_[fromR][3] = std::move(grid_[fromR][0]);
            if (grid_[fromR][3] != nullptr)
            {
                grid_[fromR][3]->setMoved(true);
            }
        }
        else if (move.getType() == MoveType::Promotion)
        {
            Color color = grid_[toR][toC]->getColor();
            switch (move.getPromotion())
            {
            case PieceType::Rook:
                grid_[toR][toC] = std::make_unique<Rook>(color);
                break;
            case PieceType::Bishop:
                grid_[toR][toC] = std::make_unique<Bishop>(color);
                break;
            case PieceType::Knight:
                grid_[toR][toC] = std::make_unique<Knight>(color);
                break;
            case PieceType::Queen:
            default:
                grid_[toR][toC] = std::make_unique<Queen>(color);
                break;
            }
            grid_[toR][toC]->setMoved(true);
        }

        if (move.getType() == MoveType::DoublePawnPush)
        {
            enPassantTarget_ = Position((fromR + toR) / 2, fromC);
        }
        else
        {
            enPassantTarget_ = Position(-1, -1);
        }

        return captured;
    }

    const Position& Board::getEnPassantTarget() const
    {
        return enPassantTarget_;
    }

    void Board::setEnPassantTarget(const Position& pos)
    {
        enPassantTarget_ = pos;
    }

    Position Board::findKing(Color color) const
    {
        for (int r = 0; r < 8; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                const Piece* piece = grid_[r][c].get();
                if (piece != nullptr && piece->getColor() == color && piece->getType() == PieceType::King)
                {
                    return Position(r, c);
                }
            }
        }
        return Position(-1, -1);
    }

    bool Board::isSquareAttacked(const Position& target, Color byColor) const
    {
        if (!target.isValid())
        {
            return false;
        }

        for (int r = 0; r < 8; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                const Piece* piece = grid_[r][c].get();
                if (piece == nullptr || piece->getColor() != byColor)
                {
                    continue;
                }

                Position pos(r, c);
                PieceType type = piece->getType();

                if (type == PieceType::Pawn)
                {
                    int dir = (byColor == Color::White) ? 1 : -1;
                    if (pos.offset(dir, -1) == target || pos.offset(dir, 1) == target)
                    {
                        return true;
                    }
                }
                else if (type == PieceType::King)
                {
                    int dr = std::abs(r - target.getRow());
                    int dc = std::abs(c - target.getCol());
                    if (dr <= 1 && dc <= 1 && (dr != 0 || dc != 0))
                    {
                        return true;
                    }
                }
                else
                {
                    std::vector<Move> moves = piece->getPseudoLegalMoves(pos, *this);
                    for (const auto& m : moves)
                    {
                        if (m.getTo() == target)
                        {
                            return true;
                        }
                    }
                }
            }
        }

        return false;
    }

    bool Board::isInCheck(Color color) const
    {
        Position kingPos = findKing(color);
        if (!kingPos.isValid())
        {
            return false;
        }
        return isSquareAttacked(kingPos, oppositeColor(color));
    }

    std::vector<Move> Board::getLegalMovesFrom(const Position& from) const
    {
        const Piece* piece = getPieceAt(from);
        if (piece == nullptr)
        {
            return {};
        }

        Color color = piece->getColor();
        std::vector<Move> moves = piece->getPseudoLegalMoves(from, *this);

        for (auto it = moves.begin(); it != moves.end(); )
        {
            Board simulation = *this;
            simulation.movePiece(*it);
            if (simulation.isInCheck(color))
            {
                it = moves.erase(it);
            }
            else
            {
                ++it;
            }
        }

        return moves;
    }

    std::vector<Move> Board::getLegalMoves(Color color) const
    {
        std::vector<Move> allMoves;

        for (int r = 0; r < 8; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                const Piece* piece = grid_[r][c].get();
                if (piece != nullptr && piece->getColor() == color)
                {
                    std::vector<Move> pieceMoves = getLegalMovesFrom(Position(r, c));
                    allMoves.insert(allMoves.end(), pieceMoves.begin(), pieceMoves.end());
                }
            }
        }

        return allMoves;
    }

    GameStatus Board::getGameStatus(Color sideToMove) const
    {
        std::vector<Move> legal = getLegalMoves(sideToMove);
        bool inCheck = isInCheck(sideToMove);

        if (legal.empty())
        {
            return inCheck ? GameStatus::Checkmate : GameStatus::Stalemate;
        }
        return inCheck ? GameStatus::Check : GameStatus::InProgress;
    }

    std::string Board::serialize() const
    {
        std::ostringstream oss;

        for (int r = 7; r >= 0; --r)
        {
            int emptyCount = 0;
            for (int c = 0; c < 8; ++c)
            {
                const Piece* piece = grid_[r][c].get();
                if (piece == nullptr)
                {
                    ++emptyCount;
                }
                else
                {
                    if (emptyCount > 0)
                    {
                        oss << emptyCount;
                        emptyCount = 0;
                    }
                    oss << piece->getSymbol();
                }
            }
            if (emptyCount > 0)
            {
                oss << emptyCount;
            }
            if (r > 0)
            {
                oss << '/';
            }
        }

        return oss.str();
    }

    void Board::deserialize(const std::string& data)
    {
        Board temp;
        int row = 7;
        int col = 0;

        for (char ch : data)
        {
            if (ch == '/')
            {
                if (col != 8 || row == 0)
                {
                    throw std::invalid_argument("Invalid FEN format");
                }
                --row;
                col = 0;
            }
            else if (ch >= '1' && ch <= '8')
            {
                col += static_cast<int>(ch - '0');
                if (col > 8)
                {
                    throw std::invalid_argument("Invalid FEN format");
                }
            }
            else
            {
                std::unique_ptr<Piece> piece = createPieceFromChar(ch);
                if (piece == nullptr || col >= 8)
                {
                    throw std::invalid_argument("Invalid FEN format");
                }
                temp.grid_[row][col] = std::move(piece);
                ++col;
            }
        }

        if (row != 0 || col != 8)
        {
            throw std::invalid_argument("Invalid FEN format");
        }

        *this = std::move(temp);
    }
}
