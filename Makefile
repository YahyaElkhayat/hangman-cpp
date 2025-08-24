# Hangman Game Makefile

# Compiler settings
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
TARGET = hangman
SOURCES = main.cpp hangman_game.cpp
HEADERS = hangman_game.h
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Compile the game
$(TARGET): $(OBJECTS)
	@echo "🔗 Linking Hangman game..."
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "✅ Build successful!"
	@echo "🎮 Run with: ./$(TARGET)"

# Compile object files
%.o: %.cpp $(HEADERS)
	@echo "🔨 Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean compiled files
clean:
	@echo "🧹 Cleaning up..."
	rm -f $(TARGET) $(OBJECTS)
	@echo "✅ Clean complete!"

# Run the game
run: $(TARGET)
	@echo "🚀 Starting Hangman game..."
	./$(TARGET)

# Install dependencies (if needed)
install:
	@echo "📦 Checking dependencies..."
	@which g++ > /dev/null || (echo "❌ G++ not found! Install with: sudo apt install g++" && exit 1)
	@echo "✅ All dependencies satisfied!"

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)
	@echo "🐛 Debug build complete!"

# Help target
help:
	@echo "🎮 Hangman Game - Available commands:"
	@echo "  make        - Compile the game"
	@echo "  make run    - Compile and run the game"
	@echo "  make clean  - Remove compiled files"
	@echo "  make debug  - Build with debug information"
	@echo "  make install- Check dependencies"
	@echo "  make help   - Show this help"

# Declare phony targets
.PHONY: all clean run install debug help
