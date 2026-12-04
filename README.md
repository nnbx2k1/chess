# C++ OOP Chess Project

A modular **2-Player Chess** game engineered in **C++17** for the Object-Oriented Programming (**POO**) module.

## Documentation & Learning Roadmap

1. **[ARCHITECTURE.md](ARCHITECTURE.md)** — Complete OOP architecture, Mermaid UML class diagrams, Stack vs. Heap & `std::unique_ptr` ownership model, forward declarations, Diamond Problem analysis, and full POO syllabus mapping.
2. **[GUIDE.md](GUIDE.md)** — Step-by-step **Task 0 to Task 12** implementation guide with method specifications, C++ traps to avoid, unit test checkpoints, and interactive **POO Exam Self-Check** questions.

## Project Structure

```text
Chess/
├── Makefile                  # Compilation (.cpp -> .o) & Linking (.o -> bin/chess)
├── CMakeLists.txt            # Optional CMake configuration
├── ARCHITECTURE.md           # Software architecture & UML diagrams
├── GUIDE.md                  # Task-by-task implementation & exam prep guide
├── include/chess/            # Header files (.h) organized by layer
│   ├── core/                 # Types.h, Position.h, Move.h, Board.h, Game.h
│   ├── pieces/               # Abstract Piece.h + Pawn.h, Rook.h, Knight.h, Bishop.h, Queen.h, King.h
│   ├── players/              # IPlayer.h interface, HumanPlayer.h
│   ├── ui/                   # IRenderer.h interface, ConsoleRenderer.h
│   └── utils/                # History.h template, ISerializable.h interface
├── src/                      # Implementation files (.cpp) + main.cpp
├── tests/                    # Unit tests (test_main.cpp)
└── saves/                    # Saved FEN game states
```

## Quick Commands

```bash
# Compile and build the main executable (bin/chess)
make

# Build and run the game
make run

# Build and run the unit test suite (bin/chess_tests)
make test

# Remove build/ and bin/ artifacts
make clean
```
