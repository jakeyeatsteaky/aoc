
#include "util.h"
#include <cctype>
#include <iostream>
#include <cassert>
#include <fstream>
#include <vector>

/*
Part 1: 279
Part 2: 1110
    - 784 too low
*/

std::string macPath = "/Users/jbaker1/_jake/Projects_Ideas_/AdventOfCode_2026/inputs/day3.txt";
std::string linuxPath = "/home/jbaker1/jake-repos/Projects_Ideas_/AdventOfCode_2026/inputs/day3.txt";

using Grid = std::vector<std::vector<char>>;

// expected return = 2
Grid example = {
    {'#', '.', '.', '.', '#', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '#', '.', '.', '.', '#'},
    {'.', '.', '.', '.', '.', '.', '.'},
    {'#', '.', '.', '.', '#', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '#', '.', '.', '.', '#'}
};

// expected return = 30
Grid example2 = {
    {'#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#'}
};

Grid examplePart2 = {
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#'}
};

Grid examplePart2b = {
    {'#', '.', '#', '#', '#'},
    {'.', '#', '#', '.', '#'},
    {'#', '#', '.', '#', '#'},
    {'.', '#', '.', '#', '.'},
    {'.', '#', '#', '.', '#'}
};

Grid examplePart2x = {
    {'.', '#', '.', '.', '.'},
    {'.', '.', '.', '.', '#'},
    {'.', '.', '.', '.', '.'},
    {'#', '.', '.', '.', '.'},
    {'.', '.', '.', '#', '.'}
};

Grid examplePart2c = {
    {'.', '.', '#', '.', '.'},
    {'.', '.', '.', '.', '.'},
    {'#', '.', '.', '.', '#'},
    {'.', '.', '.', '.', '.'},
    {'.', '.', '#', '.', '.'}
};

Grid examplePart2d = {
    {'.', '.', '.', '.', '#', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.'},
    {'#', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '#'},
    {'.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '#', '.', '.', '.', '.'}
};

template <typename T>
T determineExpansionFactor(T x, T y, T w, T h) {
    T h_dist = w - x;
    T v_dist = h - y;
    return std::min(h_dist, v_dist);
}

bool boundsCheck(int x, int y, size_t width, size_t height) {
    if (x < 0 || x >= width) {
        return false;
    }
    if (y < 0 || y >= height) {
        return false;
    }
    return true;
}

bool quiet = true;
template <typename T>
T checkForExpandingSquares(T x, T y, T expansionFactor, const Grid& map) {
    if (x + expansionFactor >= map[0].size()) return 0;
    bool success = map[x][y] == '#' &&
        map[x][y+expansionFactor] == '#' &&
        map[x+expansionFactor][y+expansionFactor] == '#' &&
        map[x+expansionFactor][y] == '#';
    if (success && !quiet) {
        std::cout << "Found one at: " << x << ", " << y << ": " << expansionFactor << std::endl;
    }
    return success;
}

template <typename T>
T checkForRotatedSquares(T x, T y, T expansionFactor, const Grid& map) {
    T count = 0;
    for (T skewFactor = 1; skewFactor <= expansionFactor; skewFactor++) {
        T effectiveExpansion = expansionFactor - skewFactor + 1;
        if (!boundsCheck(x,y, map[0].size(), map.size())) {
            return count;
        }
        bool cont = false;
        auto nextX = x;
        auto nextY = y;
        if (map[nextY][nextX] == '#') {
            cont = true;
        }
        if (cont) {
            nextX = nextX+effectiveExpansion;
            nextY = nextY + skewFactor;
            if (!boundsCheck(nextX,nextY, map[0].size(), map.size())) {
                continue;
                // return count;
            }
            if (map[nextY][nextX] == '#') {
                cont = true;
            } else {
                cont = false;
            }
        }

        if (cont) {
            nextX = nextX - skewFactor;
            nextY = nextY + effectiveExpansion;
            if (!boundsCheck(nextX,nextY, map[0].size(), map.size())) {
                // return count;
                continue;
            }
            if (map[nextY][nextX] == '#') {
                cont = true;
            } else {
                cont = false;
            }
        }

        if (cont) {
            nextX = nextX - effectiveExpansion;
            nextY = nextY - skewFactor;
            if (!boundsCheck(nextX,nextY, map[0].size(), map.size())) {
                // return count;
                continue;
            }
            if (map[nextY][nextX] == '#') {
                cont = true;
            } else {
                cont = false;
            }
        }
        // bool success = (
        //     map[x][y] == '#' &&
        //     map[x+effectiveExpansion][y+skewFactor] == '#' &&
        //     map[x-skewFactor][y+effectiveExpansion] == '#' &&
        //     map[x-effectiveExpansion][y-skewFactor] == '#'
        // );
        if (cont) {
            count++;
        }
    }
    return count;
}

size_t analyzeMap(const Grid& map) {
    size_t mapWidth = map.at(0).size();
    size_t mapHeight = map.size();
    size_t count = 0;
    for(size_t i = 0; i < mapWidth; i++) {
        for (size_t j = 0; j < mapHeight; j++) {
            auto expansionFactor = determineExpansionFactor(i, j, mapWidth, mapHeight);
            for (size_t N = 1; N <= expansionFactor; N++) {
                count += checkForExpandingSquares(i, j, N, map);
            }
            auto maxExpansion = std::min(mapWidth, mapHeight);
            for (size_t N = 1; N <= maxExpansion; N++) {
                count += checkForRotatedSquares(i, j, N,  map);
            }
        }
    }
    return count;
}

Grid parseInput(const std::string& path) {
    std::vector<std::vector<char>> ret{};
    std::fstream file(path);
    if (!file.is_open()){
        std::cout << "Failed to open file: " << path << std::endl;
        return ret;
    }

    std::string line;
    while(std::getline(file, line)) {
        std::vector<char> inner{};
        for (auto c : line) {
            inner.push_back(c);
        }
        ret.push_back(inner);
    }
    return ret;
}

int main() { 
    // auto count = analyzeMap(examplePart2);
    // auto count2 = analyzeMap(examplePart2d);
    // auto count3 = analyzeMap(examplePart2x);
    // auto count2 = analyzeMap(example2);
    // std::cout << "Count: " << count << std::endl;
    // std::cout << "Count2: " << count3 << std::endl;

    // Grid map = parseInput(macPath);
    RaiiTimer rt;
    Grid map = parseInput(linuxPath);
    auto count3 = analyzeMap(map);
    std::cout << "Count 3: " << count3 << std::endl;
    return 0;
}



