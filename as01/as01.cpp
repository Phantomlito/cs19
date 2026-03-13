#include <iostream>
#include <cstdint>
#include <ctype.h>  // i wanna upper case all the chars
#include <string>
#include <cfloat>  // might not be needed read more about this
#include <iomanip>  // std::setprecision(3)
#include <cmath>

int main(){
    uint64_t counts['Z' - 'A' + 1] = {0};  // isnt that overkill(the type not the array size)?
    constexpr int BUFFER_SIZE = 8192;
    char buffer[BUFFER_SIZE];
    double total_count = 0;  // for percentage

    for (std::cin.read(buffer, BUFFER_SIZE); std::cin.gcount(); std::cin.read(buffer, BUFFER_SIZE)){
        for (int i = 0; i < std::cin.gcount(); ++i){
            buffer[i] = toupper(buffer[i]);

            if (buffer[i] >= 'A' && buffer[i] <= 'Z'){
                ++counts[buffer[i] - 'A'];
                ++total_count;
            }
        }
    }

    for (int i = 0; i < 26; ++i){
        double amount = (counts[i] * 100) / total_count;
        if (counts[i] > 0){
            char letter = ('A' + i);
            std::string asterisk;
            int rounded = std::ceil(amount);
            for (int i = 0; i < rounded; i++){
                asterisk += "*";
            }

            std::cout << letter << '\t' << counts[i] << '\t' << asterisk << '\n';
        }
    }
}
