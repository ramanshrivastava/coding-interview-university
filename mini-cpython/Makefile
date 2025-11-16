# Mini-CPython Makefile
# Learning-focused Python interpreter implementation

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude
LDFLAGS =

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
TEST_DIR = tests
BIN_DIR = bin

# Source files
LEXER_SRC = $(SRC_DIR)/lexer/tokenizer.c
PARSER_SRC = $(SRC_DIR)/parser/parser.c
COMPILER_SRC = $(SRC_DIR)/compiler/codegen.c $(SRC_DIR)/compiler/symtable.c
VM_SRC = $(SRC_DIR)/vm/vm.c
OBJECTS_SRC = $(SRC_DIR)/objects/object.c $(SRC_DIR)/objects/intobject.c
RUNTIME_SRC = $(SRC_DIR)/runtime/memory.c
MAIN_SRC = $(SRC_DIR)/main.c

# All source files (for now, just lexer)
ALL_SRC = $(LEXER_SRC) $(MAIN_SRC)

# Object files
OBJ = $(ALL_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Executable
TARGET = $(BIN_DIR)/mini-python

# Test executables
TEST_LEXER = $(BIN_DIR)/test_lexer

# Default target
all: $(TARGET)

# Create necessary directories
$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $(BUILD_DIR)/lexer $(BUILD_DIR)/parser $(BUILD_DIR)/compiler \
	         $(BUILD_DIR)/vm $(BUILD_DIR)/objects $(BUILD_DIR)/runtime \
	         $(BIN_DIR)

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Link object files to create executable
$(TARGET): $(OBJ) | $(BIN_DIR)
	@echo "Linking $@..."
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDFLAGS)
	@echo "✓ Built mini-python successfully!"

# Build and run tests
test: test-lexer

test-lexer: $(BUILD_DIR)/lexer/tokenizer.o $(TEST_DIR)/unit/test_lexer.c | $(BIN_DIR)
	@echo "Building lexer tests..."
	$(CC) $(CFLAGS) $(TEST_DIR)/unit/test_lexer.c $(BUILD_DIR)/lexer/tokenizer.o -o $(TEST_LEXER)
	@echo "Running lexer tests..."
	./$(TEST_LEXER)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "✓ Cleaned build artifacts"

# Run the interpreter
run: $(TARGET)
	./$(TARGET)

# Run with a file
run-file: $(TARGET)
	./$(TARGET) examples/simple.py

# Debug with gdb
debug: $(TARGET)
	gdb ./$(TARGET)

# Show bytecode for a file
disassemble: $(TARGET)
	./tools/visualizer/show_bytecode.py examples/simple.py

# Help target
help:
	@echo "Mini-CPython Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all          - Build mini-python (default)"
	@echo "  test         - Run all tests"
	@echo "  test-lexer   - Run lexer tests only"
	@echo "  clean        - Remove build artifacts"
	@echo "  run          - Run REPL"
	@echo "  run-file     - Run examples/simple.py"
	@echo "  debug        - Debug with gdb"
	@echo "  disassemble  - Show bytecode for examples/simple.py"
	@echo "  help         - Show this help message"

# Phony targets
.PHONY: all test test-lexer clean run run-file debug disassemble help
