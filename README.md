# 🎮 Hangman Game (C++)

A feature-rich, object-oriented Hangman game written in C++ with colorful terminal interface, multiple word categories, hints system, and comprehensive statistics tracking.

## ✨ Features

### 🎯 Game Features
- **4 Word Categories**: Animals, Countries, Programming Languages, Movies
- **Intelligent Hint System**: Context-aware hints for each word
- **Visual Hangman Drawing**: Progressive ASCII art hangman
- **Color-Coded Interface**: Beautiful ANSI colored terminal output
- **Input Validation**: Robust error handling and user input validation

### 📊 Statistics & Progress
- **Game Statistics**: Win/loss tracking, win rate calculation
- **Category Performance**: Track wins by category
- **Average Performance**: Monitor wrong guesses per game
- **Session Persistence**: Statistics maintained throughout play session

### 🎨 User Experience
- **Clean Interface**: Professional menu system with Unicode boxes
- **Visual Feedback**: Color-coded correct/incorrect guesses
- **Progress Tracking**: Visual display of guessed letters
- **Emoji Integration**: Modern emoji-enhanced visual elements

## 🚀 Quick Start

### Prerequisites
- **G++ Compiler** (C++17 support)
- **Linux/Unix Terminal** (for colors and clear screen)

### Installation & Running

**Using Make (Recommended):**
```bash
# Navigate to the project directory
cd hangman-cpp

# Compile and run in one command
make run

# Or compile first, then run separately
make
./hangman
```

**Manual Compilation:**
```bash
g++ -Wall -Wextra -std=c++17 -O2 -o hangman main.cpp hangman_game.cpp
./hangman
```

## 🎮 How to Play

### Main Menu Options
1. **🎯 Start New Game** - Begin a new hangman game
2. **📚 View Rules** - Learn game rules and see categories
3. **📊 View Statistics** - Check your performance stats
4. **💡 Show Hint** - Get a hint for the current word (during game)
5. **🚪 Quit Game** - Exit with final statistics

### Game Flow
1. **Select Category**: Choose from Animals, Countries, Programming, or Movies
2. **Start Guessing**: Enter letters one at a time
3. **Track Progress**: See your guessed letters and hangman progress
4. **Use Hints**: Get helpful hints when stuck
5. **Win or Lose**: Complete the word or run out of guesses

### Word Categories

#### 🦁 Animals
- Elephant, Giraffe, Hippopotamus, Rhinoceros, Chimpanzee, Kangaroo, Dolphin, Penguin
- **Hints**: Physical descriptions and characteristics

#### 🌍 Countries  
- Argentina, Brazil, Canada, Denmark, Egypt, Finland, Germany, Ireland
- **Hints**: Geographic and cultural references

#### 💻 Programming Languages
- JavaScript, Python, TypeScript, Golang, Ruby, Swift, Kotlin, Rust
- **Hints**: Language characteristics and creators

#### 🎬 Movies
- Inception, Interstellar, Gladiator, Titanic, Avatar, Matrix, Godfather, Casablanca
- **Hints**: Plot descriptions and themes

## 🛠️ Technical Architecture

### Object-Oriented Design
```cpp
class HangmanGame {
    // Game state management
    // Statistics tracking
    // Category system
    // User interface
};
```

### Key Components
- **GameStats Structure**: Comprehensive statistics tracking
- **WordCategory Structure**: Organized word lists with hints
- **Modular Functions**: Separation of concerns for maintainability
- **ANSI Color Support**: Cross-platform color terminal output

### File Structure
```
hangman-cpp/
├── main.cpp           # Entry point
├── hangman_game.h     # Class declarations and structures
├── hangman_game.cpp   # Game implementation
├── Makefile           # Build system
├── README.md          # This documentation
└── hangman            # Compiled executable
```

## 🎨 Visual Elements

### Hangman Drawing Progression
```
Stage 0:    Stage 3:    Stage 6:
  ╔═══╗       ╔═══╗       ╔═══╗
  ║   ║       ║   ║       ║   ║
  ║            ║   😵       ║   😵
  ║            ║  /|\      ║  /|\
  ║            ║            ║  / \
══╩══        ══╩══        ══╩══
```

### Color Scheme
- 🔵 **Blue**: Titles and headers
- 🟢 **Green**: Correct guesses and wins
- 🔴 **Red**: Incorrect guesses and hangman
- 🟡 **Yellow**: Hints and information
- 🟣 **Magenta**: Word display
- 🔶 **Cyan**: User prompts and menus

## 📊 Statistics System

### Tracked Metrics
- **Games Played**: Total number of games
- **Games Won**: Successful completions
- **Win Rate**: Percentage of games won
- **Average Wrong Guesses**: Performance metric
- **Category Wins**: Performance by word category

### Example Statistics Display
```
╔═══════════ GAME STATISTICS ═══════════╗
║ Games Played:                       15 ║
║ Games Won:                           9 ║
║ Win Rate:                         60.0% ║
║ Avg Wrong Guesses:                  2.3 ║
╚════════════════════════════════════════╝

Category Performance:
• Animals: 3 wins
• Countries: 2 wins
• Programming Languages: 4 wins
```

## 🔧 Build System

### Make Targets
- `make` or `make all` - Build the game
- `make run` - Build and run the game
- `make clean` - Remove compiled files
- `make debug` - Build with debug information
- `make install` - Check dependencies
- `make help` - Show available commands

### Compiler Flags
- **-Wall -Wextra**: Comprehensive warnings
- **-std=c++17**: Modern C++ standard
- **-O2**: Optimization for performance

## 🚀 Advanced Features

### Hint System
Each word comes with a contextually relevant hint:
- **Animals**: Physical characteristics and behaviors
- **Countries**: Geographic and cultural clues
- **Programming**: Language features and origins
- **Movies**: Plot summaries and themes

### Input Validation
- **Letter-only input**: Prevents invalid characters
- **Duplicate prevention**: Won't accept already-guessed letters
- **Error recovery**: Handles invalid input gracefully

### Statistics Persistence
- Session-based statistics tracking
- Category-wise performance analysis
- Performance metrics calculation

## 🎯 Game Rules

1. **Word Selection**: Random word chosen from selected category
2. **Guessing**: Enter one letter at a time
3. **Wrong Guesses**: 6 maximum incorrect guesses
4. **Winning**: Guess all letters before hangman is complete
5. **Hints**: Use hints strategically when stuck

## 🔮 Future Enhancements

Potential additions for future versions:
- **File-based high scores** with persistent storage
- **Custom word lists** loaded from files
- **Multiplayer mode** for two players
- **Difficulty levels** with varying word lengths
- **Sound effects** for terminal environments that support them
- **Web interface** using C++ backend

## 🐛 Troubleshooting

**Build Issues:**
- Ensure G++ with C++17 support is installed
- Check that all source files are present

**Display Issues:**
- Colors require ANSI-compatible terminal
- Use modern terminal emulators for best emoji support

**Runtime Issues:**
- Game handles invalid input automatically
- Press Enter when prompted to continue

## 💡 Tips for Players

- **Start with vowels** (a, e, i, o, u) - they appear in most words
- **Use hints strategically** - they provide valuable context
- **Learn category patterns** - improve performance over time
- **Track your statistics** - monitor improvement across sessions

## 🎊 Credits

Built with modern C++ best practices, featuring:
- **Object-oriented design** for maintainability
- **STL containers** for efficient data management  
- **Exception safety** with proper error handling
- **Professional code organization** with header/implementation separation

**Ready to test your vocabulary and deduction skills? Start playing now!** 🎮✨
