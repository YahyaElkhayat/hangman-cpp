#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <cctype>

// Game constants
const int MAX_WRONG_GUESSES = 6;

// ANSI Color Codes
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string BLUE = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN = "\033[36m";
const std::string RESET = "\033[0m";

// Word categories
std::vector<std::string> animals = {"elephant", "giraffe", "hippopotamus", "rhinoceros", "chimpanzee", "kangaroo"};
std::vector<std::string> countries = {"argentina", "brazil", "canada", "denmark", "egypt", "finland"};
std::vector<std::string> programming = {"javascript", "python", "typescript", "golang", "ruby", "swift"};

// Function prototypes
void print_title();
void print_menu();
void print_rules();
void print_hangman(int wrong_guesses);
void print_word(const std::string& word, const std::string& guessed_letters);
std::string get_random_word(int category);
char get_player_guess(const std::string& guessed_letters);
void play_game();
void clear_screen();

int main() {
    srand(time(0));
    int choice;

    do {
        print_menu();
        std::cout << "Enter your choice (1-3): ";
        std::cin >> choice;
        
        while (std::cin.fail() || choice < 1 || choice > 3) {
            std::cout << RED << "Invalid input! Please enter 1, 2, or 3: " << RESET;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cin >> choice;
        }

        switch(choice) {
            case 1:
                play_game();
                break;
            case 2:
                print_rules();
                break;
            case 3:
                std::cout << YELLOW << "\nThanks for playing Hangman! Goodbye! 👋\n" << RESET << std::endl;
                break;
        }

        if (choice != 3) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }

    } while (choice != 3);

    return 0;
}

void print_title() {
    std::cout << BLUE << " HANGMAN GAME " << RESET << std::endl;
    std::cout << "============================" << std::endl;
}

void print_menu() {
    clear_screen();
    print_title();
    std::cout << CYAN << "1. Start New Game" << RESET << std::endl;
    std::cout << YELLOW << "2. View Rules" << RESET << std::endl;
    std::cout << RED << "3. Quit Game" << RESET << std::endl;
    std::cout << "============================" << std::endl;
}

void print_rules() {
    clear_screen();
    std::cout << YELLOW << "===== HANGMAN RULES =====" << RESET << std::endl;
    std::cout << "1. A random word is chosen from a category of your choice." << std::endl;
    std::cout << "2. Guess one letter at a time to reveal the word." << std::endl;
    std::cout << "3. You have " << MAX_WRONG_GUESSES << " wrong guesses before you lose." << std::endl;
    std::cout << "4. If you guess the word before you run out of guesses, you win!" << std::endl;
    std::cout << "===========================" << std::endl;
}

void print_hangman(int wrong_guesses) {
    std::cout << RED;
    std::cout << "  +---+\n";
    std::cout << "  |   |" << (wrong_guesses > 0 ? "   O" : "") << "\n";
    std::cout << "  |   |" << (wrong_guesses > 1 ? "  /" : "") << (wrong_guesses > 2 ? "|" : "") << (wrong_guesses > 3 ? "\\" : "") << "\n";
    std::cout << "  |   |" << (wrong_guesses > 4 ? "  /" : "") << (wrong_guesses > 5 ? " \\" : "") << "\n";
    std::cout << "  |   |" << "\n";
    std::cout << "=========" << RESET << "\n";
}

void print_word(const std::string& word, const std::string& guessed_letters) {
    std::cout << MAGENTA << "Word: ";
    for (char letter : word) {
        if (guessed_letters.find(letter) != std::string::npos) {
            std::cout << GREEN << letter << " ";
        } else {
            std::cout << "_ ";
        }
    }
    std::cout << RESET << std::endl;
}

std::string get_random_word(int category) {
    const std::vector<std::string>* word_list = nullptr;

    switch(category) {
        case 1:
            word_list = &animals;
            break;
        case 2:
            word_list = &countries;
            break;
        case 3:
            word_list = &programming;
            break;
    }

    return (*word_list)[rand() % word_list->size()];
}

char get_player_guess(const std::string& guessed_letters) {
    char guess;
    std::cout << CYAN << "Enter your guess: " << RESET;
    std::cin >> guess;
    guess = tolower(guess);

    while (guessed_letters.find(guess) != std::string::npos || !isalpha(guess)) {
        std::cout << RED << "Invalid guess! Please enter a new letter: " << RESET;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> guess;
        guess = tolower(guess);
    }

    return guess;
}

void play_game() {
    int category_choice;
    clear_screen();
    print_title();
    std::cout << "Choose a word category:" << std::endl;
    std::cout << "1. Animals" << std::endl;
    std::cout << "2. Countries" << std::endl;
    std::cout << "3. Programming" << std::endl;
    std::cout << "Enter your choice (1-3): ";
    std::cin >> category_choice;

    while (std::cin.fail() || category_choice < 1 || category_choice > 3) {
        std::cout << RED << "Invalid input! Please enter 1, 2, or 3: " << RESET;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> category_choice;
    }

    std::string word_to_guess = get_random_word(category_choice);
    std::string guessed_letters = "";
    int wrong_guesses = 0;
    bool game_over = false;

    while (!game_over) {
        clear_screen();
        print_hangman(wrong_guesses);
        std::cout << std::endl;
        print_word(word_to_guess, guessed_letters);
        std::cout << YELLOW << "Guessed letters: " << guessed_letters << RESET << std::endl;

        char guess = get_player_guess(guessed_letters);
        guessed_letters += guess;

        if (word_to_guess.find(guess) == std::string::npos) {
            wrong_guesses++;
            std::cout << RED << "\nIncorrect guess!" << RESET << std::endl;
        } else {
            std::cout << GREEN << "\nCorrect guess!" << RESET << std::endl;
        }

        bool word_guessed = true;
        for (char letter : word_to_guess) {
            if (guessed_letters.find(letter) == std::string::npos) {
                word_guessed = false;
                break;
            }
        }

        if (word_guessed) {
            clear_screen();
            print_hangman(wrong_guesses);
            print_word(word_to_guess, guessed_letters);
            std::cout << GREEN << "\nCongratulations! You guessed the word: " << word_to_guess << RESET << std::endl;
            game_over = true;
        } else if (wrong_guesses >= MAX_WRONG_GUESSES) {
            clear_screen();
            print_hangman(wrong_guesses);
            std::cout << RED << "\nGame over! The word was: " << word_to_guess << RESET << std::endl;
            game_over = true;
        }

        if (!game_over) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }
    }
}

void clear_screen() {
    system("clear");
}
