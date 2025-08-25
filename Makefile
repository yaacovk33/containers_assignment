# yaacovkrawiec@gmail.com

CXX = clang++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -Iinclude
VALGRIND_FLAGS = --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose

# Directories
INCLUDE_DIR = include
SRC_DIR = src
TESTS_DIR = tests

# Source files
HEADERS = $(INCLUDE_DIR)/MyContainer.hpp $(INCLUDE_DIR)/MyContainer.tpp $(INCLUDE_DIR)/doctest.hpp
DEMO_SRC = $(SRC_DIR)/Demo.cpp
TEST_SRC = $(TESTS_DIR)/test.cpp

# Output executables
DEMO_EXEC = demo
TEST_EXEC = test_runner

.PHONY: all Main test valgrind clean

# Default target
all: Main test

# Main target - runs the demo
Main: $(DEMO_EXEC)
	@echo "Running demo program..."
	@./$(DEMO_EXEC)

# Build demo executable
$(DEMO_EXEC): $(DEMO_SRC) $(HEADERS)
	@echo "Compiling demo program..."
	@$(CXX) $(CXXFLAGS) -o $(DEMO_EXEC) $(DEMO_SRC)

# Build test executable
$(TEST_EXEC): $(TEST_SRC) $(HEADERS)
	@echo "Compiling test program..."
	@$(CXX) $(CXXFLAGS) -o $(TEST_EXEC) $(TEST_SRC)

# Test target - builds and runs unit tests
test: $(TEST_EXEC)
	@echo "Running unit tests..."
	@./$(TEST_EXEC)

# Valgrind target - checks for memory leaks
valgrind: $(DEMO_EXEC) $(TEST_EXEC)
	@echo "Running valgrind on demo program..."
	@valgrind $(VALGRIND_FLAGS) ./$(DEMO_EXEC) > valgrind_demo.log 2>&1
	@echo "Demo valgrind results saved to valgrind_demo.log"
	@echo "Running valgrind on test program..."
	@valgrind $(VALGRIND_FLAGS) ./$(TEST_EXEC) > valgrind_test.log 2>&1
	@echo "Test valgrind results saved to valgrind_test.log"
	@echo "Valgrind analysis complete. Check log files for details."

# Clean target - removes all generated files
clean:
	@echo "Cleaning up..."
	@rm -f $(DEMO_EXEC) $(TEST_EXEC)
	@rm -f valgrind_demo.log valgrind_test.log
	@rm -f *.o *.gch
	@echo "Clean complete."

