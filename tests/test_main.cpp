#include <algorithm>
#include <cassert>
#include <cstdio>
#include <iostream>
#include <memory>
#include <sstream>
#include "chess/core/Board.h"
#include "chess/core/Game.h"
#include "chess/core/Move.h"
#include "chess/core/Position.h"
#include "chess/core/Types.h"
#include "chess/pieces/King.h"
#include "chess/pieces/Knight.h"
#include "chess/pieces/Pawn.h"
#include "chess/pieces/Queen.h"
#include "chess/pieces/Rook.h"
#include "chess/players/HumanPlayer.h"
#include "chess/ui/ConsoleRenderer.h"
#include "chess/utils/History.h"

using namespace chess;

static bool containsMove(const std::vector<Move>& moves, const Position& from, const Position& to, MoveType type = MoveType::Normal)
{
    return std::any_of(moves.begin(), moves.end(), [&](const Move& m)
    {
        return m.getFrom() == from && m.getTo() == to && m.getType() == type;
    });
}

static void testPosition()
{
    Position e2 = Position::fromAlgebraic("e2");
    assert(e2.getRow() == 1);
    assert(e2.getCol() == 4);
    assert(e2.isValid());
    assert(e2.toAlgebraic() == "e2");

    Position bad = Position::fromAlgebraic("z9");
    assert(!bad.isValid());
    assert(bad.toAlgebraic() == "invalid");

    assert(Position(1, 4).offset(2, -1) == Position(3, 3));
    assert(Position(1, 4) != Position(3, 3));

    std::ostringstream oss;
    oss << e2;
    assert(oss.str() == "e2");
}

static void testMove()
{
    Move m1(Position::fromAlgebraic("e2"), Position::fromAlgebraic("e4"), MoveType::DoublePawnPush);
    assert(m1.toString() == "e2e4");
    assert(m1.getType() == MoveType::DoublePawnPush);

    Move m2(Position::fromAlgebraic("e7"), Position::fromAlgebraic("e8"), MoveType::Promotion, PieceType::Queen);
    assert(m2.toString() == "e7e8q");
    assert(m2.getPromotion() == PieceType::Queen);

    Move m3(Position::fromAlgebraic("e7"), Position::fromAlgebraic("e8"), MoveType::Promotion, PieceType::Queen);
    assert(m2 == m3);
}

static void testBoardAndPieces()
{
    Board emptyBoard;
    emptyBoard.setPieceAt(Position::fromAlgebraic("d4"), std::make_unique<Queen>(Color::White));
    assert(emptyBoard.getPieceAt(Position::fromAlgebraic("d4"))->getPseudoLegalMoves(Position::fromAlgebraic("d4"), emptyBoard).size() == 27);

    emptyBoard.setPieceAt(Position::fromAlgebraic("a1"), std::make_unique<Knight>(Color::White));
    assert(emptyBoard.getPieceAt(Position::fromAlgebraic("a1"))->getPseudoLegalMoves(Position::fromAlgebraic("a1"), emptyBoard).size() == 2);

    Board copy = emptyBoard;
    copy.movePiece(Move(Position::fromAlgebraic("d4"), Position::fromAlgebraic("d8")));
    assert(emptyBoard.getPieceAt(Position::fromAlgebraic("d4")) != nullptr);
    assert(emptyBoard.getPieceAt(Position::fromAlgebraic("d8")) == nullptr);
    assert(copy.getPieceAt(Position::fromAlgebraic("d8")) != nullptr);

    Board standard;
    standard.setupStandardBoard();
    assert(standard.getPieceAt(Position::fromAlgebraic("d1"))->getType() == PieceType::Queen);
    assert(standard.getPieceAt(Position::fromAlgebraic("d1"))->getColor() == Color::White);
    assert(standard.getPieceAt(Position::fromAlgebraic("e8"))->getType() == PieceType::King);
    assert(standard.getPieceAt(Position::fromAlgebraic("e8"))->getColor() == Color::Black);
    assert(standard.getPieceAt(Position::fromAlgebraic("e2"))->getPseudoLegalMoves(Position::fromAlgebraic("e2"), standard).size() == 2);

    Board promoBoard;
    promoBoard.setPieceAt(Position::fromAlgebraic("e7"), std::make_unique<Pawn>(Color::White));
    auto promoMoves = promoBoard.getPieceAt(Position::fromAlgebraic("e7"))->getPseudoLegalMoves(Position::fromAlgebraic("e7"), promoBoard);
    assert(promoMoves.size() == 4);
    promoBoard.movePiece(Move(Position::fromAlgebraic("e7"), Position::fromAlgebraic("e8"), MoveType::Promotion, PieceType::Queen));
    assert(promoBoard.getPieceAt(Position::fromAlgebraic("e8"))->getType() == PieceType::Queen);
}

static void testCheckAndCheckmate()
{
    Board scholars;
    scholars.setupStandardBoard();
    scholars.movePiece(Move(Position::fromAlgebraic("e2"), Position::fromAlgebraic("e4"), MoveType::DoublePawnPush));
    scholars.movePiece(Move(Position::fromAlgebraic("e7"), Position::fromAlgebraic("e5"), MoveType::DoublePawnPush));
    scholars.movePiece(Move(Position::fromAlgebraic("f1"), Position::fromAlgebraic("c4")));
    scholars.movePiece(Move(Position::fromAlgebraic("b8"), Position::fromAlgebraic("c6")));
    scholars.movePiece(Move(Position::fromAlgebraic("d1"), Position::fromAlgebraic("h5")));
    scholars.movePiece(Move(Position::fromAlgebraic("g8"), Position::fromAlgebraic("f6")));
    scholars.movePiece(Move(Position::fromAlgebraic("h5"), Position::fromAlgebraic("f7")));
    assert(scholars.getGameStatus(Color::Black) == GameStatus::Checkmate);

    Board pinBoard;
    pinBoard.setPieceAt(Position::fromAlgebraic("e1"), std::make_unique<King>(Color::White));
    pinBoard.setPieceAt(Position::fromAlgebraic("e2"), std::make_unique<Rook>(Color::White));
    pinBoard.setPieceAt(Position::fromAlgebraic("e8"), std::make_unique<Rook>(Color::Black));
    pinBoard.setPieceAt(Position::fromAlgebraic("a8"), std::make_unique<King>(Color::Black));

    auto rookMoves = pinBoard.getLegalMovesFrom(Position::fromAlgebraic("e2"));
    assert(containsMove(rookMoves, Position::fromAlgebraic("e2"), Position::fromAlgebraic("e3")));
    assert(containsMove(rookMoves, Position::fromAlgebraic("e2"), Position::fromAlgebraic("e8")));
    assert(!containsMove(rookMoves, Position::fromAlgebraic("e2"), Position::fromAlgebraic("d2")));
    assert(!containsMove(rookMoves, Position::fromAlgebraic("e2"), Position::fromAlgebraic("f2")));
}

static void testCastlingAndEnPassant()
{
    Board castleBoard;
    castleBoard.setPieceAt(Position::fromAlgebraic("e1"), std::make_unique<King>(Color::White));
    castleBoard.setPieceAt(Position::fromAlgebraic("h1"), std::make_unique<Rook>(Color::White));
    castleBoard.setPieceAt(Position::fromAlgebraic("e8"), std::make_unique<King>(Color::Black));

    auto moves = castleBoard.getLegalMoves(Color::White);
    assert(containsMove(moves, Position::fromAlgebraic("e1"), Position::fromAlgebraic("g1"), MoveType::CastleKingSide));

    castleBoard.movePiece(Move(Position::fromAlgebraic("e1"), Position::fromAlgebraic("g1"), MoveType::CastleKingSide));
    assert(castleBoard.getPieceAt(Position::fromAlgebraic("g1"))->getType() == PieceType::King);
    assert(castleBoard.getPieceAt(Position::fromAlgebraic("f1"))->getType() == PieceType::Rook);

    Board blockedCastle;
    blockedCastle.setPieceAt(Position::fromAlgebraic("e1"), std::make_unique<King>(Color::White));
    blockedCastle.setPieceAt(Position::fromAlgebraic("h1"), std::make_unique<Rook>(Color::White));
    blockedCastle.setPieceAt(Position::fromAlgebraic("f8"), std::make_unique<Rook>(Color::Black));
    blockedCastle.setPieceAt(Position::fromAlgebraic("a8"), std::make_unique<King>(Color::Black));
    auto blockedMoves = blockedCastle.getLegalMoves(Color::White);
    assert(!containsMove(blockedMoves, Position::fromAlgebraic("e1"), Position::fromAlgebraic("g1"), MoveType::CastleKingSide));

    Board epBoard;
    epBoard.setPieceAt(Position::fromAlgebraic("e1"), std::make_unique<King>(Color::White));
    epBoard.setPieceAt(Position::fromAlgebraic("e8"), std::make_unique<King>(Color::Black));
    epBoard.setPieceAt(Position::fromAlgebraic("e5"), std::make_unique<Pawn>(Color::White));
    epBoard.setPieceAt(Position::fromAlgebraic("d7"), std::make_unique<Pawn>(Color::Black));
    epBoard.movePiece(Move(Position::fromAlgebraic("d7"), Position::fromAlgebraic("d5"), MoveType::DoublePawnPush));

    auto whiteMoves = epBoard.getLegalMovesFrom(Position::fromAlgebraic("e5"));
    assert(containsMove(whiteMoves, Position::fromAlgebraic("e5"), Position::fromAlgebraic("d6"), MoveType::EnPassant));

    epBoard.movePiece(Move(Position::fromAlgebraic("e5"), Position::fromAlgebraic("d6"), MoveType::EnPassant));
    assert(epBoard.getPieceAt(Position::fromAlgebraic("d6"))->getType() == PieceType::Pawn);
    assert(epBoard.getPieceAt(Position::fromAlgebraic("d5")) == nullptr);
}

static void testHumanPlayer()
{
    Board board;
    board.setupStandardBoard();

    std::istringstream fakeInput("invalid_move\ne2 e4\n");
    HumanPlayer white("Alice", Color::White, fakeInput);
    auto action = white.getNextAction(board, board.getLegalMoves(Color::White));
    assert(action.type == PlayerActionType::PlayMove);
    assert(action.move.toString() == "e2e4");

    std::istringstream cmdInput("save test.fen\nundo\nquit\n");
    HumanPlayer cmdPlayer("Bob", Color::Black, cmdInput);
    auto a1 = cmdPlayer.getNextAction(board, board.getLegalMoves(Color::Black));
    assert(a1.type == PlayerActionType::Save);
    assert(a1.filename == "test.fen");
    auto a2 = cmdPlayer.getNextAction(board, board.getLegalMoves(Color::Black));
    assert(a2.type == PlayerActionType::Undo);
    auto a3 = cmdPlayer.getNextAction(board, board.getLegalMoves(Color::Black));
    assert(a3.type == PlayerActionType::Quit);
}

static void testHistory()
{
    History<int> intHistory;
    assert(intHistory.empty());
    intHistory.push(10);
    intHistory.push(20);
    assert(intHistory.size() == 2);
    assert(intHistory.pop() == 20);
    assert(intHistory.peek() == 10);

    History<Board> boardHistory;
    Board board;
    board.setupStandardBoard();
    boardHistory.push(board);
    board.movePiece(Move(Position::fromAlgebraic("e2"), Position::fromAlgebraic("e4"), MoveType::DoublePawnPush));
    assert(board.getPieceAt(Position::fromAlgebraic("e2")) == nullptr);

    Board restored = boardHistory.pop();
    assert(restored.getPieceAt(Position::fromAlgebraic("e2")) != nullptr);
    assert(restored.getPieceAt(Position::fromAlgebraic("e4")) == nullptr);
}

static void testSerializationAndGame()
{
    Board board;
    board.setupStandardBoard();
    std::string fen = board.serialize();
    assert(fen == "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR");

    Board loaded;
    loaded.deserialize(fen);
    assert(loaded.serialize() == fen);

    std::istringstream wInput("e2e4\nquit\n");
    std::istringstream bInput("quit\n");
    Game game(
        std::make_unique<HumanPlayer>("W", Color::White, wInput),
        std::make_unique<HumanPlayer>("B", Color::Black, bInput),
        std::make_unique<ConsoleRenderer>());

    const std::string tempPath = "saves/test_save.fen";
    assert(game.saveGame(tempPath));
    assert(game.loadGame(tempPath));
    std::remove(tempPath.c_str());
}

int main()
{
    testPosition();
    testMove();
    testBoardAndPieces();
    testCheckAndCheckmate();
    testCastlingAndEnPassant();
    testHumanPlayer();
    testHistory();
    testSerializationAndGame();
    std::cout << "[TESTS] All assertions passed!\n";
    return 0;
}
