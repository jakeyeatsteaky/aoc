#include <array>
#include <climits>
#include <stdio.h>
#include <span>
#include <iostream>
#include <vector>
#include <fstream>


/*
Part 1 answer: 183804900
Part 2 answer: 205555632
*/
auto parseFile(std::string_view path) -> std::vector<unsigned> {
    std::vector<unsigned> ret{};
    std::fstream file(path.data());
    if (!file.is_open()) {
        printf("Failed to parse file at: %s\n", path.data());
        return ret;
    }
    std::string line;
    while (std::getline(file, line)) {
        ret.push_back(std::stoi(line));
    }
    return ret;
}

template <typename T>
uint64_t findMostCommon(std::span<T> nums) {
    std::array<unsigned,1000> occurences{};
    for (const auto num : nums) {
        occurences[num] += 1;
    }
    unsigned highest = 0;
    unsigned hIdx = 0;
    for (auto num = 0; num < occurences.size(); num++) {
        if (occurences[num] > highest) {
            highest = occurences[num];
            hIdx = num;
        }
    }

    occurences[hIdx] = 0;

    unsigned middle = 0;
    unsigned mIdx = 0;
    for (auto num = 0; num < occurences.size(); num++) {
        if (occurences[num] > middle) {
            middle = occurences[num];
            mIdx = num;
        }
    }

    occurences[mIdx] = 0;

    unsigned lowest = 0;
    unsigned lIdx = 0;
    for (auto num = 0; num < occurences.size(); num++) {
        if (occurences[num] > lowest) {
            lowest = occurences[num];
            lIdx = num;
        }
    }

    return static_cast<uint64_t>(hIdx * mIdx * lIdx);
}

template <typename T>
uint64_t findLeastCommon(std::span<T> nums) {
    std::array<unsigned,1000> occurences{};
    occurences.fill(INT_MAX);
    for (const auto num : nums) {
        if (occurences[num] == INT_MAX)
            occurences[num] = 0;
        occurences[num] += 1;
    }
    unsigned lowest = INT_MAX;
    unsigned lowIdx = 0;
    for (auto num = 0; num < occurences.size(); num++) {
        if (occurences[num] < lowest) {
            lowest = occurences[num];
            lowIdx = num;
        }
    }

    occurences[lowIdx] = INT_MAX;

    unsigned middle = INT_MAX;
    unsigned mIdx = 0;
    for (auto num = 0; num < occurences.size(); num++) {
        if (occurences[num] < middle) {
            middle = occurences[num];
            mIdx = num;
        }
    }

    occurences[mIdx] = INT_MAX;

    unsigned third = INT_MAX;
    unsigned lIdx = 0;
    for (auto num = 0; num < occurences.size(); num++) {
        if (occurences[num] < third) {
            third = occurences[num];
            lIdx = num;
        }
    }

    std::cout << lowIdx << std::endl;
    std::cout << mIdx << std::endl;
    std::cout << lIdx << std::endl;
    return static_cast<uint64_t>(lowIdx * mIdx * lIdx);
}

std::array<unsigned, 21> sample_nums = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43, 76, 43, 78, 57, 45, 57, 76, 43, 43, 76};

int main() {
    // Part 1
    auto nums = parseFile("/Users/jbaker1/_jake/Projects_Ideas_/AdventOfCode_2026/inputs/day1_input_part_1.txt");
    auto ret = findMostCommon<unsigned>(nums);
    auto ret2 = findLeastCommon<unsigned>(nums);

    // auto ret = findMostCommon<unsigned>(sample_nums);
    // auto ret2 = findLeastCommon<unsigned>(sample_nums);
    std::cout << ret << std::endl;
    std::cout << ret2 << std::endl;

    return 0;
}