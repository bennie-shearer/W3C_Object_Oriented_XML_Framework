# Makefile for XML Framework v4.1.0 Enterprise Edition
# Author: Bennie Shearer (retired)
# Date: 2026-01-03

# =============================================================================
# Configuration
# =============================================================================
CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -O2
CXXFLAGS_DEBUG := -std=c++20 -Wall -Wextra -Wpedantic -g -O0 -DDEBUG
LDFLAGS := -pthread

# Directories
SRC_DIR := src
INC_DIR := include
TEST_DIR := tests
EXAMPLE_DIR := examples
BUILD_DIR := build
BIN_DIR := bin

# Source files
LIB_SRC := $(SRC_DIR)/xml_framework.cpp
TEST_SRC := $(TEST_DIR)/test_xml_framework.cpp
EXAMPLE_SRC := $(wildcard $(EXAMPLE_DIR)/*.cpp)

# Object files
LIB_OBJ := $(BUILD_DIR)/xml_framework.o

# Binaries
TEST_BIN := $(BIN_DIR)/test_xml_framework
EXAMPLE_BINS := $(patsubst $(EXAMPLE_DIR)/%.cpp,$(BIN_DIR)/%,$(EXAMPLE_SRC))

# =============================================================================
# Platform Detection
# =============================================================================
ifeq ($(OS),Windows_NT)
    PLATFORM := Windows
    EXE_EXT := .exe
    RM := del /Q
    MKDIR := mkdir
else
    PLATFORM := $(shell uname -s)
    EXE_EXT :=
    RM := rm -f
    MKDIR := mkdir -p
endif

# =============================================================================
# Targets
# =============================================================================
.PHONY: all clean test examples debug release help dirs

all: dirs $(LIB_OBJ) $(TEST_BIN) $(EXAMPLE_BINS)

# Create directories
dirs:
	@$(MKDIR) $(BUILD_DIR) 2>/dev/null || true
	@$(MKDIR) $(BIN_DIR) 2>/dev/null || true

# Library object
$(BUILD_DIR)/xml_framework.o: $(LIB_SRC) $(INC_DIR)/xml_framework.hpp | dirs
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

# Test binary
$(TEST_BIN): $(TEST_SRC) $(LIB_OBJ) | dirs
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) $^ -o $@ $(LDFLAGS)

# Example binaries
$(BIN_DIR)/%: $(EXAMPLE_DIR)/%.cpp $(LIB_OBJ) | dirs
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) $^ -o $@ $(LDFLAGS)

# Debug build
debug: CXXFLAGS := $(CXXFLAGS_DEBUG)
debug: clean all

# Release build (optimized)
release: CXXFLAGS := $(CXXFLAGS) -O3 -DNDEBUG
release: clean all

# Run tests
test: $(TEST_BIN)
	@echo "Running XML Framework v4.0.0 Tests..."
	@$(TEST_BIN)

# Build examples only
examples: dirs $(EXAMPLE_BINS)
	@echo "Examples built successfully!"

# Clean build artifacts
clean:
	$(RM) $(BUILD_DIR)/*.o 2>/dev/null || true
	$(RM) $(BIN_DIR)/*$(EXE_EXT) 2>/dev/null || true

# Help
help:
	@echo "XML Framework v4.0.0 Build System"
	@echo "================================="
	@echo ""
	@echo "Targets:"
	@echo "  all      - Build library, tests, and examples (default)"
	@echo "  test     - Build and run tests"
	@echo "  examples - Build examples only"
	@echo "  debug    - Build with debug symbols"
	@echo "  release  - Build optimized release"
	@echo "  clean    - Remove build artifacts"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Platform: $(PLATFORM)"
	@echo "Compiler: $(CXX)"

# =============================================================================
# Version Information
# =============================================================================
.PHONY: version
version:
	@echo "XML Framework v4.0.0 Enterprise Edition"
	@echo "Author: Bennie Shearer (retired)"
	@echo "Date: 2025-12-23"
	@echo "C++ Standard: C++20"
