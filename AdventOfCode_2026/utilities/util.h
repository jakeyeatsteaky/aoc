#pragma once
#include <chrono>
#include <string_view>
#include <vector>

auto parseFile(std::string_view path) -> std::vector<unsigned>;
auto parseString(std::string_view path) -> std::string;

class RaiiTimer {
public:
    explicit RaiiTimer();
    ~RaiiTimer();

private:
    std::chrono::time_point<std::chrono::high_resolution_clock> start_;
};