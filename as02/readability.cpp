#include <algorithm>  // for `std::sort()` or find_first_of()
#include <cctype>     // for ispunct();
#include <cmath>
#include <cstdint>
#include <iostream>

bool has_letter(std::string maybe_word) {
    for (char c : maybe_word) {
        if (isalpha(c)) {
            return true;
        }
    }
    return false;
}

bool has_punct(std::string word) {
    for (char c : word) {
        if (c == '.' || c == '?' || c == '!') {
            return true;
        }
    }
    return false;
}

bool is_sent(std::string word) {
    if (word.find_last_of(".?!") != std::string::npos) {
        for (size_t i = 0; i < word.find_last_of(".?!"); ++i) {
            if (isalpha(word[i])) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    int char_count = 0;
    int sent_count = 0;
    int word_count = 0;
    for (std::string token; std::cin >> token;) {
        if (has_letter(token)) {
            ++word_count;
            for (size_t i = 0; i < token.size(); ++i) {
                if (isalpha(token[i])) {
                    ++char_count;
                }
            }
            if (is_sent(token)) {
                ++sent_count;
            }
        }
    }

    // ARI CALCULATIONS
    double char_word_ratio = static_cast<double>(char_count) / word_count;
    double word_sent_ratio = static_cast<double>(word_count) / sent_count;
    int ari = std::ceil(4.71 * char_word_ratio + 0.5 * word_sent_ratio - 21.43);

    std::cout << char_count << " characters\n"
              << word_count << " words\n"
              << sent_count << " sentences\n"
              << "ARI: " << ari << ' ';

    /// SWITCH BREAK apparently unnecessary ///
    switch (ari) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            std::cout << "(Second Grade)\n";
            break;
        case 4:
            std::cout << "(Third Grade)\n";
            break;
        case 5:
            std::cout << "(Fourth Grade)\n";
            break;
        case 6:
            std::cout << "(Fifth Grade)\n";
            break;
        case 7:
            std::cout << "(Sixth Grade)\n";
            break;
        case 8:
            std::cout << "(Seventh Grade)\n";
            break;
        case 9:
            std::cout << "(Eigth Grade)\n";
            break;
        case 10:
            std::cout << "(Ninth Grade)\n";
            break;
        case 11:
            std::cout << "(Tenth Grade)\n";
            break;
        case 12:
            std::cout << "(Eleventh Grade)\n";
            break;
        case 13:
            std::cout << "(Twelfth Grade)\n";
            break;
        default:
            std::cout << "(Smarty-pants)\n";
    }
}
