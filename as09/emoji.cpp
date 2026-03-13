#include <algorithm>
#include <cassert>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

bool hex_converable(const std::string& input) {
  for (char c : input) {
    if (!std::isxdigit(c)) {
      return false;
    }
  }
  return true;
}

std::string size_match(const std::string input) {
  if (input.size() >= 4) {
    return input;
  }
    int fillzeros = (4 - input.size());
    return std::string(fillzeros, '0') + input;
}

int main() {
  std::unordered_map<std::string, std::string> cp_map, name_map, hex_map;

  // =========== open file and assign key, value pairs ===========
  std::ifstream file("/srv/datasets/utf8.txt");
  std::string line;
  while (std::getline(file, line)) {  // each line of the file
    std::string cp_key, name_key, hex_key;
    std::istringstream emoji_data(line);

    if (std::getline(emoji_data, cp_key, '\t') && std::getline(emoji_data, name_key, '\t') &&
        std::getline(emoji_data, hex_key, '\t')) {
      std::string map_value = "";

      std::istringstream byte_hex(hex_key);
      std::string byte_str;
      while (byte_hex >> byte_str) {
        unsigned int byte_value = std::stoul(byte_str, nullptr, 16);
        map_value += byte_value;
      }

      // not actually hex js cp w/o u prefix
      hex_key = cp_key;
      hex_key.erase(0, 2);
      // hex_key.erase(std::remove(hex_key.begin(), hex_key.end(), ' '), hex_key.end());
      cp_map[cp_key] = map_value;
      name_map[name_key] = map_value;
      hex_map[hex_key] = map_value;
    }
  }

  std::string input;
  std::vector<std::string> output;
  while (std::getline(std::cin, input) /*&& input != "a"*/) {
    std::transform(input.begin(), input.end(), input.begin(), ::toupper);
    if (input == "U+000A" || input == "A") {
      output.push_back("\n");
    }
    if (input.size() >= 2 && input[0] == 'U' && input[1] == '+') {  // check if unicode
      output.push_back(cp_map[input]);
    } else if (hex_converable(input)) {
      std::string hex_sized = size_match(input);
      output.push_back(hex_map[hex_sized]);
    } else if (name_map.contains(input)) {
      output.push_back(name_map[input]);
    }
  }

  for (const std::string& emoji : output) {
    std::cout << emoji;
  }
}  // main function
