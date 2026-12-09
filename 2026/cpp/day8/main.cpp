#include <cmath>
#include <iostream>
#include <fstream>
#include <string>

char binary_search_char_at(std::string seed, size_t index) {
    size_t seed_length = seed.size();
    size_t start = 0;

    /* Extended string with seed "abc"
     * Step 0: seed length      -> "abc"
     * Step 1: seed length + 1  -> "abca"           (append "a")
     * Step 2: seed length + 3  -> "abcabc"         (append "bc")
     * Step 3: seed length + 6  -> "abcabcbac"      (append "bac")
     * Step 4: seed length + 10 -> "abcabcbacbcba"  (append "bcba")
     */
    while (index >= seed_length) {
        size_t relative_index = index - seed_length;
        size_t step = (std::sqrt(8 * relative_index + 1) + 1) / 2;
        size_t block_start = seed_length + step * (step - 1) / 2;

        size_t offset = index - block_start;
        index = 2 * step - 2 - offset;
    }

    return seed[index];
}

int main(int argc, char *argv[]) {
    std::ifstream file;

    file.open("./input.txt");

    std::string line;

    std::string seed;
    size_t start;
    size_t length;

    int i = 0;
    while (std::getline(file, line)) {
        int pos = line.find(':');
        if (i == 0) {
            seed = line.substr(pos + 2, line.size());
        } else if (i == 1) {
           start = std::stoi(line.substr(pos + 2, line.size())) - 1;
        } else if (i == 2) {
           length = std::stoi(line.substr(pos + 2, line.size()));
        }
        i++;
    }

    std::string password;
    for (size_t index = start; index < start + length; index++) {
        password.push_back(binary_search_char_at(seed, index));
    }
    std::cout << password << std::endl;

    password = std::string();
    start += 100000000000000;
    for (size_t index = start; index < start + length; index++) {
        password.push_back(binary_search_char_at(seed, index));
    }
    std::cout << password << std::endl;

    return 0;
}
