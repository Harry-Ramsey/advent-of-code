#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <map>

int main(int argc, char *argv[]) {
    std::ifstream file;
    std::string line;

    struct frequencey_struct {
        int key;
        int value;
    };

    file.open("./input.txt");

    std::map<int, int> frequencey_map;

    while (std::getline(file, line)) {
        int value = std::stoi(line);
        if (frequencey_map.find(value) == frequencey_map.end())
            frequencey_map[value] = 0;

        frequencey_map[value] += 1;
    }

    auto cmp = [](frequencey_struct left, frequencey_struct right) {
        /*
         * > - For smallest
         * < - For largest
         */
        return left.value > right.value;
    };

    std::priority_queue<frequencey_struct, std::vector<frequencey_struct>, decltype(cmp)> max_heap(cmp);

    for (auto &key: frequencey_map) {
        frequencey_struct frequency;
        frequency.key = key.first;
        frequency.value = key.second;
        max_heap.push(frequency);
    }

    int num1, num2, num3;
    num1 = max_heap.top().key;
    max_heap.pop();
    num2 = max_heap.top().key;
    max_heap.pop();
    num3 = max_heap.top().key;
    max_heap.pop();

    std::cout << num1 << " * " << num2 << " * " << num3 << " = " << (num1 * num2 * num3) << std::endl;

    return 0;
}
