CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude

# Linker flags (e.g., library paths -L/path/to/lib, sanitizers, rpath)
LDFLAGS  := -L/usr/local/lib

# Libraries to link (order matters; placed at the end of the link command)
LDLIBS   := -lpqxx -lcpp-httplib
TEST_LIBS := -lcppunit $(LDLIBS)

# Directories
SRC_DIR   := src
TEST_DIR  := tests
BUILD_DIR := build
BIN_DIR   := bin

# Targets
APP_TARGET  := $(BIN_DIR)/server
TEST_TARGET := $(BIN_DIR)/run_tests

# Source files
MAIN_SRC    := $(SRC_DIR)/main.cpp
COMMON_SRCS := $(filter-out $(MAIN_SRC), $(wildcard $(SRC_DIR)/*.cpp))
TEST_SRCS   := $(wildcard $(TEST_DIR)/*.cpp)

# Object files
MAIN_OBJ    := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/$(SRC_DIR)/%.o, $(MAIN_SRC))
COMMON_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/$(SRC_DIR)/%.o, $(COMMON_SRCS))
TEST_OBJS   := $(patsubst $(TEST_DIR)/%.cpp, $(BUILD_DIR)/$(TEST_DIR)/%.o, $(TEST_SRCS))

# Default rule: build main app
.PHONY: all
all: $(APP_TARGET)

# Build and run tests
.PHONY: test
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Link main application binary
$(APP_TARGET): $(MAIN_OBJ) $(COMMON_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Link test binary
$(TEST_TARGET): $(TEST_OBJS) $(COMMON_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $^ -o $@ $(TEST_LIBS)

# Compile source files
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
