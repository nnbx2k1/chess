#include <iostream>
#include <chess/core/Position.h>
#include <chess/core/Move.h>
#include <chess/core/Types.h>

int main() {

    chess::Position a = chess::Position(3,3);
    chess::Position b = chess::Position(4,4);

    chess::Move move = chess::Move(a,b,chess::MoveType::Promotion,chess::PieceType::Queen);

    std::cout << move.toString();
}
