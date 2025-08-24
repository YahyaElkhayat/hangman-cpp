#include "hangman_game.h"

HangmanGame::HangmanGame() {
    srand(time(0));
    initialize_categories();
    reset_game();
}

void HangmanGame::initialize_categories() {
    // Animals category
    WordCategory animals;
    animals.name = "Animals";
    animals.words = {"elephant", "giraffe", "hippopotamus", "rhinoceros", "chimpanzee", "kangaroo", "dolphin", "penguin"};
    animals.hints = {"Large mammal with trunk", "Tall African animal with long neck", "Large water mammal", 
                    "Horned thick-skinned mammal", "Intelligent primate", "Australian hopping marsupial", 
                    "Intelligent sea mammal", "Flightless Antarctic bird"};
    
    // Countries category
    WordCategory countries;
    countries.name = "Countries";
    countries.words = {"argentina", "brazil", "canada", "denmark", "egypt", "finland", "germany", "ireland"};
    countries.hints = {"South American country, famous for tango", "Largest South American country", 
                      "Northern American country with maple leaf", "Scandinavian country, birthplace of LEGO",
                      "African country with ancient pyramids", "Nordic country, land of Nokia", 
                      "European country, known for Oktoberfest", "European island country, green landscapes"};
    
    // Programming category
    WordCategory programming;
    programming.name = "Programming Languages";
    programming.words = {"javascript", "python", "typescript", "golang", "ruby", "swift", "kotlin", "rust"};
    programming.hints = {"Web scripting language", "Snake-named programming language", 
                        "Typed version of a web language", "Google's programming language",
                        "Gem-named programming language", "Apple's programming language",
                        "JetBrains' Android language", "Systems programming language by Mozilla"};
    
    // Movies category
    WordCategory movies;
    movies.name = "Movies";
    movies.words = {"inception", "interstellar", "gladiator", "titanic", "avatar", "matrix", "godfather", "casablanca"};
    movies.hints = {"Dream within a dream", "Space travel through wormhole", "Roman warrior epic",
                   "Sinking ship romance", "Blue alien world", "Reality simulation thriller",
                   "Mafia family saga", "Classic wartime romance"};
    
    categories.push_back(animals);
    categories.push_back(countries);
    categories.push_back(programming);
    categories.push_back(movies);
}

void HangmanGame::run() {
    int choice;
    
    do {
        print_menu();
        std::cout << CYAN << "Enter your choice (1-5): " << RESET;
        std::cin >> choice;
        
        while (std::cin.fail() || choice < 1 || choice > 5) {
            std::cout << RED << "Invalid input! Please enter 1-5: " << RESET;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cin >> choice;
        }
        
        switch(choice) {
            case 1:
                start_new_game();
                break;
            case 2:
                print_rules();
                break;
            case 3:
                print_statistics();
                break;
            case 4:
                show_hint();
                break;
            case 5:
                clear_screen();
                std::cout << YELLOW << "╔══════════════════════════════════╗" << std::endl;
                std::cout << "║     Thanks for playing!          ║" << std::endl;
                std::cout << "║     🎮 HANGMAN GAME 🎮           ║" << std::endl;
                std::cout << "╚══════════════════════════════════╝" << RESET << std::endl;
                if (stats.games_played > 0) {
                    std::cout << GREEN << "Final Statistics:" << RESET << std::endl;
                    print_statistics();
                }
                break;
        }
        
        if (choice != 5) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }
        
    } while (choice != 5);
}

void HangmanGame::clear_screen() {
    int result = system("clear");
    (void)result; // Suppress unused variable warning
}

void HangmanGame::print_title() {
    std::cout << BLUE << BOLD << "╔══════════════════════════════════╗" << std::endl;
    std::cout << "║          🎮 HANGMAN GAME 🎮      ║" << std::endl;
    std::cout << "╚══════════════════════════════════╝" << RESET << std::endl;
}

void HangmanGame::print_menu() {
    clear_screen();
    print_title();
    std::cout << std::endl;
    std::cout << CYAN << "1. 🎯 Start New Game" << RESET << std::endl;
    std::cout << YELLOW << "2. 📚 View Rules" << RESET << std::endl;
    std::cout << MAGENTA << "3. 📊 View Statistics" << RESET << std::endl;
    std::cout << GREEN << "4. 💡 Show Hint (during game)" << RESET << std::endl;
    std::cout << RED << "5. 🚪 Quit Game" << RESET << std::endl;
    std::cout << "══════════════════════════════════" << std::endl;
}

void HangmanGame::print_rules() {
    clear_screen();
    std::cout << YELLOW << BOLD << "╔══════════════ HANGMAN RULES ══════════════╗" << RESET << std::endl;
    std::cout << "║ 1. Choose a category for your word         ║" << std::endl;
    std::cout << "║ 2. Guess letters one at a time             ║" << std::endl;
    std::cout << "║ 3. You have " << MAX_WRONG_GUESSES << " wrong guesses before losing    ║" << std::endl;
    std::cout << "║ 4. Use hints if you get stuck              ║" << std::endl;
    std::cout << "║ 5. Guess the complete word to win!         ║" << std::endl;
    std::cout << YELLOW << "╚════════════════════════════════════════════╝" << RESET << std::endl;
    
    std::cout << std::endl << WHITE << "Available Categories:" << RESET << std::endl;
    for (size_t i = 0; i < categories.size(); ++i) {
        std::cout << CYAN << (i + 1) << ". " << categories[i].name << RESET << std::endl;
    }
}

void HangmanGame::print_statistics() {
    clear_screen();
    std::cout << MAGENTA << BOLD << "╔═══════════ GAME STATISTICS ═══════════╗" << RESET << std::endl;
    std::cout << "║ Games Played: " << std::setw(23) << stats.games_played << " ║" << std::endl;
    std::cout << "║ Games Won: " << std::setw(26) << stats.games_won << " ║" << std::endl;
    
    if (stats.games_played > 0) {
        double win_rate = (double)stats.games_won / stats.games_played * 100;
        std::cout << "║ Win Rate: " << std::setw(25) << std::fixed << std::setprecision(1) << win_rate << "% ║" << std::endl;
        double avg_wrong = (double)stats.total_wrong_guesses / stats.games_played;
        std::cout << "║ Avg Wrong Guesses: " << std::setw(16) << std::fixed << std::setprecision(1) << avg_wrong << " ║" << std::endl;
    }
    
    std::cout << MAGENTA << "╚════════════════════════════════════════╝" << RESET << std::endl;
    
    if (!stats.category_wins.empty()) {
        std::cout << std::endl << GREEN << "Category Performance:" << RESET << std::endl;
        for (const auto& pair : stats.category_wins) {
            std::cout << YELLOW << "• " << pair.first << ": " << pair.second << " wins" << RESET << std::endl;
        }
    }
}

void HangmanGame::start_new_game() {
    clear_screen();
    print_title();
    
    std::cout << std::endl << WHITE << "Choose a word category:" << RESET << std::endl;
    for (size_t i = 0; i < categories.size(); ++i) {
        std::cout << CYAN << (i + 1) << ". " << categories[i].name << RESET << std::endl;
    }
    
    int category_choice;
    std::cout << CYAN << "Enter your choice (1-" << categories.size() << "): " << RESET;
    std::cin >> category_choice;
    
    while (std::cin.fail() || category_choice < 1 || category_choice > (int)categories.size()) {
        std::cout << RED << "Invalid input! Please enter 1-" << categories.size() << ": " << RESET;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> category_choice;
    }
    
    // Select random word from chosen category
    WordCategory& selected_category = categories[category_choice - 1];
    int word_index = rand() % selected_category.words.size();
    current_word = selected_category.words[word_index];
    current_hint = selected_category.hints[word_index];
    
    // Transform to uppercase for display
    std::transform(current_word.begin(), current_word.end(), current_word.begin(), ::tolower);
    
    reset_game();
    stats.games_played++;
    
    // Game loop
    while (!game_over) {
        play_round();
    }
    
    // Update statistics
    if (won) {
        stats.games_won++;
        stats.category_wins[selected_category.name]++;
    }
    stats.total_wrong_guesses += wrong_guesses;
}

void HangmanGame::play_round() {
    clear_screen();
    print_game_state();
    
    char guess = get_player_guess();
    guessed_letters += guess;
    
    if (current_word.find(guess) != std::string::npos) {
        std::cout << GREEN << "\n✓ Correct guess!" << RESET << std::endl;
        if (is_word_guessed()) {
            won = true;
            game_over = true;
            clear_screen();
            print_game_state();
            std::cout << GREEN << BOLD << "\n🎉 CONGRATULATIONS! YOU WON! 🎉" << RESET << std::endl;
            std::cout << YELLOW << "The word was: " << current_word << RESET << std::endl;
        }
    } else {
        wrong_guesses++;
        std::cout << RED << "\n✗ Incorrect guess!" << RESET << std::endl;
        if (wrong_guesses >= MAX_WRONG_GUESSES) {
            game_over = true;
            clear_screen();
            print_game_state();
            std::cout << RED << BOLD << "\n💀 GAME OVER! 💀" << RESET << std::endl;
            std::cout << YELLOW << "The word was: " << current_word << RESET << std::endl;
        }
    }
    
    if (!game_over) {
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
}

void HangmanGame::print_hangman(int wrong_guesses) {
    std::cout << RED;
    std::cout << "    ╔═══╗" << std::endl;
    std::cout << "    ║   ║" << std::endl;
    std::cout << "    ║   " << (wrong_guesses > 0 ? "😵" : "  ") << std::endl;
    std::cout << "    ║  " << (wrong_guesses > 1 ? "/" : " ");
    std::cout << (wrong_guesses > 2 ? "|" : " ");
    std::cout << (wrong_guesses > 3 ? "\\" : " ") << std::endl;
    std::cout << "    ║  " << (wrong_guesses > 4 ? "/" : " ");
    std::cout << " " << (wrong_guesses > 5 ? "\\" : " ") << std::endl;
    std::cout << "  ══╩══" << std::endl;
    std::cout << RESET;
}

void HangmanGame::print_word() {
    std::cout << MAGENTA << "Word: ";
    for (char letter : current_word) {
        if (guessed_letters.find(letter) != std::string::npos) {
            std::cout << GREEN << letter << " ";
        } else {
            std::cout << WHITE << "_ ";
        }
    }
    std::cout << RESET << std::endl;
}

void HangmanGame::print_game_state() {
    print_hangman(wrong_guesses);
    std::cout << std::endl;
    print_word();
    std::cout << YELLOW << "Guessed letters: " << guessed_letters << RESET << std::endl;
    std::cout << CYAN << "Wrong guesses: " << wrong_guesses << "/" << MAX_WRONG_GUESSES << RESET << std::endl;
}

char HangmanGame::get_player_guess() {
    char guess;
    std::cout << CYAN << "\nEnter your guess (letter): " << RESET;
    std::cin >> guess;
    guess = tolower(guess);
    
    while (guessed_letters.find(guess) != std::string::npos || !isalpha(guess)) {
        if (guessed_letters.find(guess) != std::string::npos) {
            std::cout << RED << "You already guessed '" << guess << "'! Try another letter: " << RESET;
        } else {
            std::cout << RED << "Invalid input! Please enter a letter: " << RESET;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> guess;
        guess = tolower(guess);
    }
    
    return guess;
}

bool HangmanGame::is_word_guessed() {
    for (char letter : current_word) {
        if (guessed_letters.find(letter) == std::string::npos) {
            return false;
        }
    }
    return true;
}

void HangmanGame::show_hint() {
    if (current_word.empty()) {
        std::cout << RED << "No active game! Start a new game first." << RESET << std::endl;
        return;
    }
    
    clear_screen();
    std::cout << YELLOW << BOLD << "💡 HINT 💡" << RESET << std::endl;
    std::cout << GREEN << current_hint << RESET << std::endl;
    std::cout << std::endl;
    print_game_state();
}

void HangmanGame::reset_game() {
    guessed_letters.clear();
    wrong_guesses = 0;
    game_over = false;
    won = false;
}
