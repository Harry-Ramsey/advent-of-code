#include <iostream>
#include <fstream>
#include <map>

int main(int argc, char *argv[]) {
    std::ifstream program;
    program.open("./input.txt");

    const std::string path = "roygbv";

    std::map<char, int>frequency;

    int position = 0;
    int distance = 0;
    char instruction;
    while (program.get(instruction)) {
        if (path.find(instruction) == std::string::npos)
            break;

        do {
            position = (position + 1) % path.size();
            ++distance;
        } while (path[position] != instruction);

        if (frequency.find(instruction) == frequency.end())
            frequency[instruction] = 0;

        frequency[instruction] += 1;
    }

    std::cout << distance << std::endl;

    const int path_size = static_cast<int>(path.size());
    int max_distance = 0;
    int current = 0;
    for (int group = 0; group < path_size; group++) {
        const int target = (path_size - group) % path_size;
        const auto it = frequency.find(path[target]);
        if (it == frequency.end())
            continue;

        int first_visit = (target - current + path_size) % path_size;
        if (first_visit == 0) {
            first_visit = path_size;
        }

        max_distance += first_visit + (it->second - 1) * path_size;
        current = target;
    }

    std::cout << max_distance << std::endl;

    return 0;
}
