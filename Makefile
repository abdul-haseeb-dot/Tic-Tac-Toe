# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -mwindows
LIBS = -static -lraylib -lwinmm -lgdi32 -lopengl32 -lm

# Directories
SRC_DIR = src
INCLUDE_DIR = include
MAIN_DIR = main
OBJ_DIR = obj
BIN_DIR = bin
ASSETS_DIR = assets

# Source and object files
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
MAIN_FILES = $(wildcard $(MAIN_DIR)/*.cpp)
ALL_CPP = $(SRC_FILES) $(MAIN_FILES)
OBJECTS = $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(notdir $(ALL_CPP)))

# Target binary
TARGET = $(BIN_DIR)/TicTacToe.exe

# Default target
all: $(BIN_DIR) $(OBJ_DIR) $(TARGET) copy-assets

# Create bin and obj directories if they don't exist
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compile each .cpp into obj/.o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: $(MAIN_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Link all object files into the final binary
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@ $(LIBS)

# Copy assets to bin directory
copy-assets: $(BIN_DIR)
	cp -r $(ASSETS_DIR) $(BIN_DIR)/

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Run the game
run: all
	./$(TARGET)

.PHONY: all clean run copy-assets
