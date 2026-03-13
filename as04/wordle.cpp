#include <assert.h>
#include <cs19_wordle.h>

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

int main() {
    std::map<cs19_wordle::letter_status_t, const std::string> ansi_colors{
        {cs19_wordle::GREEN, "\033[1;30;42m"},
        {cs19_wordle::YELLOW, "\033[1;30;43m"},
        {cs19_wordle::GRAY, "\033[1;30;243m"},
        {cs19_wordle::ERROR, "\033[1;30;41m"}};

    std::ifstream file("/srv/datasets/wordle_words.txt");
    std::vector<std::string> wordle_words;
    std::vector<std::string> wordle_words_copy;  // copy

    for (std::string word; std::getline(file, word);) {
        wordle_words.push_back(word);
        wordle_words_copy.push_back(word);
    }
    file.close();

    cs19_wordle::Wordle game;  // initializing a game

    // counter for while loop. I want to nest and automatize my guesses
    while (true) {
        std::vector<std::string> guesses_vector(6, "");
        guesses_vector[0] = "ROUND";
        guesses_vector[1] = "CLIMB";
        guesses_vector[2] = "HATES";

        for (size_t i = 0; i < guesses_vector.size(); ++i) {  // every
            if (guesses_vector[i] == "") {
                std::random_device rd;
                std::mt19937 prng(rd());
                std::uniform_int_distribution<size_t> random_index(0, wordle_words.size());
                // guesses_vector[i] = (wordle_words[random_index(prng)]);
                guesses_vector[i] = (wordle_words[0]);
            }

            auto result = game.guess(guesses_vector[i]);  // 5 letter string returns 5 index letter status
            std::unordered_set<char> gray_letters;
            std::unordered_set<char> yellow_letters;
            std::unordered_set<char> green_letters;

            for (size_t c = 0; c < 5; ++c) {  // filtering letters into letter status vectors
                if (result[c] == cs19_wordle::GRAY) {
                    gray_letters.insert(guesses_vector[i][c]);
                }
                if (result[c] == cs19_wordle::YELLOW) {
                    yellow_letters.insert(guesses_vector[i][c]);
                }
                if (result[c] == cs19_wordle::GREEN) {
                    green_letters.insert(guesses_vector[i][c]);
                }
            }

            for (size_t j = 0; j < 5; j++) {  // iterating through each character in guess string
                char c = guesses_vector[i][j];
                if (gray_letters.contains(c) && !green_letters.contains(c) && !yellow_letters.contains(c)) {
                    erase_if(wordle_words, [&c](const std::string &word) { return word.contains(c); });
                } else if (green_letters.contains(c)) {  // for any green
                    erase_if(wordle_words,
                             [&c, &j](const std::string &word) { return !word.contains(c) || word[j] != c; });
                } else if (yellow_letters.contains(c) && !gray_letters.contains(c) &&
                           !green_letters.contains(c)) {
                    int c_instances = std::count(yellow_letters.begin(), yellow_letters.end(), c);
                    erase_if(wordle_words, [&c, &j, &c_instances](const std::string &word) {
                        return !word.contains(c) || std::count(word.begin(), word.end(), c) != c_instances ||
                               word[j] == c;
                    });
                } else if (yellow_letters.contains(c) && gray_letters.contains(c) &&
                           !green_letters.contains(c)) {
                    int c_instances = std::count(yellow_letters.begin(), yellow_letters.end(), c);
                    erase_if(wordle_words, [&c, &j, c_instances](const std::string &word) {
                        return std::count(word.begin(), word.end(), c) != c_instances;
                    });
                } else if (yellow_letters.contains(c) && !gray_letters.contains(c) &&
                           green_letters.contains(c)) {
                    int c_instances = std::count(green_letters.begin(), green_letters.end(), c) +
                                      std::count(yellow_letters.begin(), yellow_letters.end(), c);
                    erase_if(wordle_words, [&c, &j, &c_instances](const std::string &word) {
                        return std::count(word.begin(), word.end(), c) != c_instances;
                    });
                } else if (yellow_letters.contains(c) && gray_letters.contains(c) &&
                           gray_letters.contains(c)) {
                    int c_instances = std::count(green_letters.begin(), green_letters.end(), c) +
                                      std::count(yellow_letters.begin(), yellow_letters.end(), c);
                    erase_if(wordle_words, [&c, &j, &c_instances](const std::string &word) {
                        return std::count(word.begin(), word.end(), c) > c_instances;
                    });
                }
            }
        }
        wordle_words = wordle_words_copy;
    }
}
