#include <stdio.h>
#include <fstream>
#include <sstream>
#include <vector>

#if 0 
    Each "report" is a list of "levels" (numbers)
        Safe -> all increasing or all decreasing &&
             -> adjacent levels differ by at least one, at most three

    Process the data and determine how many reports are safe
#endif // end prompt


auto parseMatrix(const std::string& path) -> std::vector<std::vector<int>>
{
    std::vector<std::vector<int>> ret{};
    std::ifstream file("report.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string num;
            char delimiter = ' ';
            std::vector<int> inner{};
            while (std::getline(ss, num, delimiter)) {
                inner.push_back(stoi(num));
            }
            ret.push_back(inner);
        }
    }
    file.close();
    return ret;
}

bool isSafe(const std::vector<int>& vec)
{
    bool inc = vec[0] < vec[1];
    for (int i = 0; i < vec.size()-1; i++) {
        if(inc) {
            int diff = vec[i] - vec[i+1];
            if ( (diff < -3) || (diff >= 0) )
                return false; 
        } else {
            int diff = vec[i] - vec[i+1];
            if ( (diff > 3) || (diff <= 0) )
                return false; 
        }
    }
    return true;
}

bool isSafeWithDampener(const std::vector<int> vec) 
{
    if (isSafe(vec)) return true;

    for (int i = 0; i < vec.size(); i++) {
        // there has been a fail state. try removing 1 level at a time and see if its possible to be safe
        std::vector<int> modified = vec;
        modified.erase(modified.begin() + i);
        if (isSafe(modified)) 
            return true;
    }
     return false;
}

using matrix = std::vector<std::vector<int>>;
int main(int argc, char** argv)
{
    matrix mat = parseMatrix("report.txt");

    int safeCount = 0;
    int dampenedCount = 0;
    for (const auto& vec : mat) {
        if (isSafe(vec)) 
            safeCount++;
        if (isSafeWithDampener(vec))
            dampenedCount++;
        
    }
    printf("Safe Count: %d\nSafe Count w/ Dampener: %d\n", safeCount, dampenedCount);
    return 0;
}