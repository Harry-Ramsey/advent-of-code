#include <iostream>
#include <fstream>
#include <vector>

struct Coordinate {
   int x;
   int y;
};

int search_square_rotated(std::vector<std::vector<char>> &grid, Coordinate tree, int grid_height, int grid_width) {
    int rotated_count = 0;
    for (int y = tree.y + 1; y < grid_height; y++) {
        for (int x = tree.x + 1; x < grid_width; x++) {
            if (grid[y][x] != '#')
                continue;

            /* For square width = height */
            int dx = x - tree.x;
            int dy = y - tree.y;
            if (dx == 0)
                continue;

            int x2 = tree.x - dy;
            int y2 = tree.y + dx;
            int x3 = x - dy;
            int y3 = y + dx;

            if (x2 < 0 || x2 >= grid_width ||
                y2 < 0 || y2 >= grid_height ||
                x3 < 0 || x3 >= grid_width ||
                y3 < 0 || y3 >= grid_height)
                continue;

            if (grid[y2][x2] != '#')
                continue;
            if (grid[y3][x3] != '#')
                continue;

            rotated_count += 1;
        }
    }

    return rotated_count;
}

int main(int argc, char *argv[]) {
    std::ifstream file;
    file.open("./input.txt");

    std::vector<std::vector<char>> grid;
    char character;

    std::string line;
    while (std::getline(file, line)) {
        grid.emplace_back(line.begin(), line.end());
    }

    int width = grid[0].size();
    int height = grid.size();
    int tree_count = 0;
    int rotated_count = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Coordinate tree = { x, y };

            if (grid[tree.y][tree.x] != '#')
                continue;
            /* Must be a square */
            for (int offset = 1; ((tree.x + offset) < width) && ((tree.y + offset) < height) ; offset++) {
                /* No tree in corner move to next */
                if (grid[tree.y][tree.x + offset] != '#')
                    continue;
                if (grid[tree.y + offset][tree.x] != '#')
                    continue;
                if (grid[tree.y + offset][tree.x + offset] != '#')
                    continue;

                tree_count += 1;
            }

            rotated_count += search_square_rotated(grid, tree, height, width);
        }
    }

    std::cout << "tree count:" << tree_count << std::endl;
    std::cout << "rotated tree count: " << rotated_count << std::endl;
    std::cout << "total tree count: " << tree_count + rotated_count << std::endl;

    return 0;
}
