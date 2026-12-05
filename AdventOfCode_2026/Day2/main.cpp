#include "util.h"

#include <cctype>
#include <iostream>
#include <cassert>
#include <map>
#include <cstdint>
#include <array>
#include <algorithm>

/*
Part 1: 3969
Part 2: 
*/

using WaypointMap = std::map<char,std::array<uint8_t,6>>;

WaypointMap mapping = {
    {'R', {6, 1, 2, 3, 4, 5}},
    {'O', {5, 6, 1, 2, 3, 4}},
    {'Y', {4, 5, 6, 1, 2, 3}},
    {'G', {3, 4, 5, 6, 1, 2}},
    {'B', {2, 3, 4, 5, 6, 1}},
    {'V', {1, 2, 3, 4, 5, 6}}
};

size_t destAsIdx(char dest) {
    switch (dest) {
        case 'r':
        case 'R': return 0;
        case 'o':
        case 'O': return 1;
        case 'y':
        case 'Y': return 2;
        case 'g':
        case 'G': return 3;
        case 'b':
        case 'B': return 4;
        case 'v':
        case 'V': return 5;
        default: break;
    }
    assert(false);
    return 0;
}

auto calculateDistance(char current, char dest) -> uint64_t {
    auto curr = toupper(current);
    return mapping.at(curr)[destAsIdx(dest)];
}

auto furthestFrom(char current) {
    switch(current) {
        case 'r':
        case 'R':
    }
}
// compare true if first object is less
auto rearrangeProgram(std::string& oldProgram) -> void {
    // sort in order of R V B G Y O
    auto trueValue_ = [](const char& c) -> int {
        switch(c) {
            case 'r':
            case 'R': return 0;
            case 'v':
            case 'V': return 1;
            case 'b':
            case 'B': return 2;
            case 'g':
            case 'G': return 3;
            case 'y':
            case 'Y': return 4;
            case 'o':
            case 'O': return 5;
        }
        assert(false);
        return 100;
    };
    auto compare_ = [&](const char& left, const char& right) -> bool {
        return trueValue_(left) < trueValue_(right);
    };
    std::sort(oldProgram.begin(), oldProgram.end(), compare_);
}

std::string macPath = "/Users/jbaker1/_jake/Projects_Ideas_/AdventOfCode_2026/inputs/day2.txt";

int main() {

    // std::string seq = "groovyyoyo";
    // std::cout << seq << std::endl;
    // rearrangeProgram(seq);
    // std::cout << seq << std::endl;



    // std::string sequence = "obbvb";
    // auto sequence = parseString("/home/jbaker1/jake-repos/Projects_Ideas_/AdventOfCode_2026/inputs/day2.txt");
    // auto sequence = parseString(macPath.c_str());
    auto seq = parseString(macPath.c_str());
    rearrangeProgram(seq);

    // std::string sequence = "groovyyoyo";

    uint64_t distance = 0;
    char current = 'R';
    for (const auto dest : seq) {
        distance += calculateDistance(current, dest);
        current = dest;
    }

    std::cout << distance << std::endl;    
    return 0;
}


/*
#if 0
Robot follows waypoints  
Trying to figure out how far the robots current program will take it  
R O Y G B V --> colors / waypoints  Starting at red, a waypoint program would look like: roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
That order always stays the same, but the program is some combination of waypoints always incrementing 

Input: a program (roygbv.... etc) tells it which color of waypoint to go to next  
Calculating distanc:  ROYGBV from R, if the next waypoint is O --> Dist == 1
                                  R, if the next waypoint is B --> Dist == 4, R --> Dist == 6
Output: Distance which a robot travels 


// Solve:
    obbvb

    R   O   Y   G   B   V   R   O   Y   G   B   V
                                            ^

- from R, find pos 1: 1
- from pos1 find pos2: 3
- from pos2 find pos3: 6
- from pos3 find pos4: 1
- from pos4 find pos5: 5

16

Create a mapping of
   R   O   Y   G   B   V
R [6   1   2   3   4   5]
O [5   6   1   2   3   4]
Y [4   5   6   1   2   3]
G [3   4   5   6   1   2]
B [2   3   4   5   6   1]
V [1   2   3   4   5   6]

map <int, array<int>>
current = B
next = R
             R O Y G B V
map.at(B) ->[2 3 4 5 6 1 ]
`
dest as idx: R->0, 

int calcDist(current, next) 
    return map.at(current)[destAsIdx(next)];

#endif

PART 2
When a robot is about to move, it should alwys get the next instruction
that would cause it to move the furthest

rearrange the program such that it travels the furthest distance

R Y B R Y --> R R B B Y Y

groovyyoyo --> R V G Y Y O O O O

R :   G R O O V Y Y O Y O
      ^
R start at R.  From there, iterate through for the furthestFrom(R)
            if is furthestFrom(curr)
                sequence += string.at(i);
                string.at(i) = X

    it could just be sort in order of R V B G Y O
*/