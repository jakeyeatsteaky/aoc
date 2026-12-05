
#include "util.h"
#include <string>
#include <stdio.h>
#include <fstream>
#include <chrono>
#include <iostream>
#include <cstdint>

RaiiTimer::RaiiTimer(): start_(std::chrono::high_resolution_clock::now()) {}
RaiiTimer::~RaiiTimer() {
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "\tTOTAL TIME: " << std::chrono::duration_cast<std::chrono::milliseconds>(end - start_) << std::endl;
}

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

auto parseString(std::string_view path) -> std::string {
    std::string ret{};
    std::fstream file(path.data());
    if (!file.is_open()) {
        printf("Failed to parse file at: %s\n", path.data());
        return ret;
    }
    std::string line;
    while (std::getline(file, line)) {
        ret+=line;
    }
    return ret;
}