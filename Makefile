# ============================================================================
# Chess OOP Project - Makefile
# Demonstrates the 2-stage C++ build pipeline (Course Section 2.2):
#   1. Compilation : .cpp + .h    --->  .o (object files in build/)
#   2. Linking     : all .o files --->  executable binary (in bin/)
# ============================================================================

CXX         := g++
CXXFLAGS    := -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -MMD -MP

TARGET      := bin/chess
TEST_TARGET := bin/chess_tests

MAIN_SRC    := src/main.cpp
ALL_SRCS    := $(wildcard src/*.cpp src/*/*.cpp)
LIB_SRCS    := $(filter-out $(MAIN_SRC), $(ALL_SRCS))

MAIN_OBJ    := $(patsubst src/%.cpp, build/src/%.o, $(MAIN_SRC))
LIB_OBJS    := $(patsubst src/%.cpp, build/src/%.o, $(LIB_SRCS))

TEST_SRCS   := $(wildcard tests/*.cpp)
TEST_OBJS   := $(patsubst tests/%.cpp, build/tests/%.o, $(TEST_SRCS))

DEPS        := $(MAIN_OBJ:.o=.d) $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all run test clean

# Default target: build the main executable
all: $(TARGET)

# Step 2 - Linking: combine object files (.o) into the final executable
$(TARGET): $(MAIN_OBJ) $(LIB_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Link unit test binary (links all project classes EXCEPT src/main.cpp)
$(TEST_TARGET): $(TEST_OBJS) $(LIB_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Step 1 - Compilation: compile each .cpp independently into a .o object file
build/src/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/tests/%.o: tests/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Convenience targets
run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(MAIN_OBJ) $(LIB_OBJS) $(TEST_OBJS) $(DEPS) $(TARGET) $(TEST_TARGET)

# Auto-generated header dependencies (.d files) so editing a .h recompiles affected .cpp files
-include $(DEPS)
