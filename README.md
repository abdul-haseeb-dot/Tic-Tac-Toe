# Tic Tac Toe Game

A modern implementation of the classic Tic Tac Toe game built with C++ and Raylib. This game features both single-player (vs AI) and multiplayer modes with a clean, intuitive graphical interface.

## Features

### Game Modes
- **Single Player**: Challenge yourself against an intelligent AI opponent
- **Double Player**: Play locally with a friend in turn-based gameplay

<img width="700" height="700" alt="image" src="https://github.com/user-attachments/assets/9c34ce7a-5190-4a71-afee-fdb37ca5de89" />

### Core Functionality
- Interactive graphical user interface with smooth animations
- Real-time score tracking for both players
- Visual feedback with winning line highlights
- Automatic turn randomization at the start of each round
- First-to-5-wins tournament system
- Draw detection and handling

### Technical Highlights
- Object-oriented design with inheritance and polymorphism
- Modular architecture with separate classes for different game components
- 60 FPS gameplay with optimized rendering
- Memory-safe resource management

## System Requirements

### Dependencies
- **Raylib**: Graphics and input handling library
- **C++17 Compiler**: GCC, Clang, or MSVC with C++17 support
- **Make**: Build automation tool

## Installation & Setup

### Prerequisites
1. Install a C++17 compatible compiler
2. Install [Raylib](https://www.raylib.com/) (a simple and easy-to-use library for game development)
3. Ensure Make is available on your system

### Building the Game

1. Clone or download the project files
2. Compile the game:
   ```bash
   make
   ```

3. Run the executable:
   ```bash
   make run
   ```

### Additional Make Commands
- `make clean` - Remove all build artifacts
- `make copy-assets` - Copy game assets to the binary directory

## Project Structure

```
TicTacToe/
├── src/                      # Source implementation files
│   ├── Button.cpp            # UI button functionality
│   ├── ComputerPlayer.cpp    # AI player implementation
│   ├── Grid.cpp              # Game board rendering
│   ├── HumanPlayer.cpp       # Human player input handling
│   ├── Player.cpp            # Base player class
│   └── Utils.cpp             # Utility functions and constants
├── include/                  # Header files
│   ├── Button.hpp
│   ├── ComputerPlayer.hpp
│   ├── Grid.hpp
│   ├── HumanPlayer.hpp
│   ├── Player.hpp
│   └── Utils.hpp
├── main/                     # Main application entry point
│   └── Main.cpp
├── assets/                   # Game assets (textures, sounds)
│   ├── x.png                 # X symbol texture
│   └── o.png                 # O symbol texture
├── bin/                      # Compiled executable and assets
├── obj/                      # Object files (generated)
├── Makefile                  # Build configuration
└── .gitignore                # Git ignore rules
```

## How to Play

### Getting Started
1. Launch the game executable
2. Choose your preferred game mode:
   - **SINGLE PLAYER**: Play against the computer AI
   - **DOUBLE PLAYER**: Play with another human player

### Gameplay
- Click on any empty cell to place your symbol (X or O)
- Players alternate turns automatically
- First player to get three symbols in a row (horizontally, vertically, or diagonally) wins the round
- The game tracks scores and plays until one player reaches 5 wins
- If all cells are filled without a winner, the round is declared a draw

### Controls
- **Mouse**: Click to interact with buttons and place symbols
- **Left Click**: Confirm selections and continue after round completion

## Architecture Overview

### Class Hierarchy
- **Player** (Abstract Base Class)
  - **HumanPlayer**: Handles mouse input for human players
  - **ComputerPlayer**: Implements AI decision-making logic

### Key Components
- **Grid**: Manages game board rendering and visual elements
- **Button**: Handles UI button creation and interaction
- **Utils**: Provides game logic utilities and constants

### AI Strategy
The computer player implements a strategic decision-making process:
1. **Win Detection**: Attempts to complete winning combinations
2. **Block Detection**: Prevents opponent from winning
3. **Center Control**: Prioritizes the center position
4. **Corner Strategy**: Favors corner positions over edges
5. **Fallback**: Takes any available position

## Build Configuration

The project uses a comprehensive Makefile with the following features:
- Automatic dependency resolution
- Separate compilation of source files
- Static linking for portable executables
- Asset management and copying
- Cross-platform compatibility flags

### Compiler Flags
- `-std=c++17`: Modern C++ standard support
- `-Wall -Wextra`: Comprehensive warning detection
- `-O2`: Optimization for performance
- `-mwindows`: Windows subsystem compatibility

## Future Improvements

### Enhanced AI Development
I plan to significantly improve the AI opponent in single-player mode by implementing:

- **Minimax Algorithm**: Advanced decision tree evaluation for optimal move selection
- **Alpha-Beta Pruning**: Performance optimization for faster AI calculations
- **Difficulty Levels**: Multiple AI skill levels (Easy, Medium, Hard, Expert)
- **Learning Capabilities**: Adaptive AI that improves based on player patterns
- **Advanced Heuristics**: More sophisticated position evaluation and strategic planning
- **Move Prediction**: Anticipation of player strategies and counter-moves

These improvements will provide a more challenging and engaging single-player experience, making the AI a formidable opponent for players of all skill levels.
