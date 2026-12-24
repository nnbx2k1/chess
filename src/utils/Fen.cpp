#include "chess/utils/Fen.h"
#include "chess/core/Board.h"
#include <cctype>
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

    std::string writeFen(const Board& board)
    {
        std::ostringstream oss;

        for (int r = 7; r >= 0; --r)
        {
            int emptyCount = 0;
            for (int c = 0; c < 8; ++c)
            {
                const Piece* piece = board.getPieceAt(Position(r, c));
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

    Board readFen(const std::string& data)
    {
        Board board;
        int row = 7;
        int col = 0;

        bool previousDigit = false;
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
                if (previousDigit || col > 8)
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
                board.setPieceAt(Position(row, col), std::move(piece));
                ++col;
            }
            previousDigit = ch >= '1' && ch <= '8';
        }

        if (row != 0 || col != 8)
        {
            throw std::invalid_argument("Invalid FEN format");
        }

        return board;
    }
}
