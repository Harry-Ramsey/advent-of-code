#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <string>
#include <vector>

int breadth_first_search(std::map<int, std::set<int>> adjacency_list, std::vector<int> start) {
    std::deque<int> search_queue;
    std::set<int> visited;

    for (auto corner : start) {
        if (visited.insert(corner).second) {
            search_queue.push_back(corner);
        }
    }

    while (!search_queue.empty()) {
        auto node = search_queue.front();
        search_queue.pop_front();

        for (auto neighbour : adjacency_list[node]) {
            if (visited.insert(neighbour).second)
                search_queue.push_back(neighbour);
        }

        if (search_queue.size() == 1)
            return search_queue.at(0);
    }

    return 0;
}

int main(int argc, char *argv[]) {
    std::ifstream file;

    file.open("./input.txt");

    std::string line;

    std::map<int, std::set<int>> adjacency_list;
    std::vector<int> corner_nodes;
    while (std::getline(file, line)) {
        int seperator = line.find('-');
        int node = std::stoi(line.substr(0, seperator));

        std::string edges = line.substr(seperator + 1, line.size());
        std::stringstream stream(edges);

        std::string edge;
        while (std::getline(stream, edge, ',')) {
            if (adjacency_list.find(node) == adjacency_list.end())
                adjacency_list[node] = std::set<int>();

            int connection = std::stoi(edge);

            adjacency_list[node].insert(connection);
            adjacency_list[connection].insert(node);
        }
    }

    for (auto kvp : adjacency_list) {
        if (kvp.second.size() == 2) {
            corner_nodes.push_back(kvp.first);
        }
    }

    std::cout << "Middle: " << breadth_first_search(adjacency_list, corner_nodes) << std::endl;

    return 0;
}
