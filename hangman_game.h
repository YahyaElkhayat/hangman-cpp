#ifndef HANGMAN_GAME_H
#define HANGMAN_GAME_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include <map>
#include <iomanip>

// Game constants
const int MAX_WRONG_GUESSES = 6;

// ANSI Color Codes
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string BLUE = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN = "\033[36m";
const std::string WHITE = "\033[37m";
const std::string BOLD = "\033[1m";
const std::string RESET = "\033[0m";

// Game statistics structure
struct GameStats {
    int games_played = 0;
    int games_won = 0;
    int total_wrong_guesses = 0;
    std::map<std::string, int> category_wins;
};

// Word categories with hints
struct WordCategory {
    std::string name;
    std::vector<std::string> words;
    std::vector<std::string> hints;
};

class HangmanGame {
private:
    GameStats stats;
    std::vector<WordCategory> categories;
    
    // Current game state
    std::string current_word;
    std::string current_hint;
    std::string guessed_letters;
    int wrong_guesses;
    bool game_over;
    bool won;
    
    // Private methods
    void initialize_categories();
    void clear_screen();
    void print_title();
    void print_hangman(int wrong_guesses);
    void print_word();
    void print_game_state();
    char get_player_guess();
    bool is_word_guessed();
    
public:
    HangmanGame();
    void run();
    void print_menu();
    void print_rules();
    void print_statistics();
    void start_new_game();
    void play_round();
    void show_hint();
    void reset_game();
};

#endif // HANGMAN_GAME_H
