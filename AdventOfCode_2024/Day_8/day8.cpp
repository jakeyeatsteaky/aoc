#include <stdio.h>
#include <vector>
#include <map>
#include <set>
#include <fstream>

#define TEST 0
#if TEST
constexpr int NUM_ROWS = 12;
constexpr int NUM_COLS = 12;
#else
constexpr int NUM_ROWS = 50;
constexpr int NUM_COLS = 50;
#endif

#ifdef PART_ONE

    single lowercase, uppercase or digit is an antenna frequency.
    Affects are applied at "antinodes" based on resonant frequency
        antinode occurs at any point which is perfectly in line with two antennas of the same frequency
        but only when one is twice as far away as the other

        An antinode cannot exist if off the map
        an antinode can exist where a different antenna may be -- this counts as an antinode

        determine the number of unique antinodes

    [x] To start, I will probably want to refer to these as a 2D map, or vector of vectors
    [x] Having a way to index the frequencies might be useful.  Basically interate through all the 
        nodes and save the x,y coordinates of shared nodes

    [x] Define collinearity -- sounds like this will be an important aspect of figuring out how to determine
        where a antinode might exist 
            -- collinearity of a set of points is the property of their lying on a single line 

    [x] what is the math to determine if two points are collinear or not?
        -- i dont think this matters anymore

    [x] Placing antinodes
        For each signal, iterate through the list of signals of the same frequency
        given this pair, determine the coordinate location of antinodes
            - Coordinate location of antinodes:
                - given the vector AB there exists an antinode at |AB| + B and A - |AB|
                - store each antinode in a map if within the bounds
    
    [ ] DEBUG
        - Output antinodes to a text file without signals
        - look at the getAntinodes function to make sure those calculations make sense


    FIRST ATTEMPT: 347 -- TOO HIGH 
    SECOND ATTEMPT: 305 -- TOO HIGH
    Third attempt : 293  -- Correct -- When checking bounds, I allowed a bound of 50,50 which is outside the map.  should have checked NUM_ROWS-1 

#endif

#if defined(PART_TWO)
    Consider resonant harmonics
    Now, antinodes occur at any grid position exactly in line with at least 2 antennas
#endif

using Grid = std::vector<std::vector<char>>;
using Coord = std::pair<int,int>;
using Coordinates = std::vector<Coord>;
using Freq = std::map<char, Coordinates>;

void printFrequencies(Freq frequencies)
{
    std::map<char, Coordinates>::iterator it = frequencies.begin();
    for (; it != frequencies.end(); it++) {
        printf("Signal: %c\n", it->first);
        std::string buffer("");
        for (int i = 0; i < it->second.size(); i++) {
            Coordinates coor = it->second;
            std::string line = "\t" + std::to_string(coor[i].first) + ", " + std::to_string(coor[i].second) + "\n";
            buffer += line;
        }
        printf("%s\n", buffer.c_str());
    }
}

Grid parseFile(const std::string& filePath)
{
    Grid grid {};
    std::fstream file(filePath);
    if (!file.is_open()) {
        printf("Failed to parse file at: %s\n", filePath);
        return grid;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::vector<char> row {};
        for (int i = 0; i < line.size(); i++) {
            row.push_back(line.at(i));
        }
        grid.push_back(row);
    }
    return grid;
}


void populateAntinodes(const std::set<Coord>& antinodes, const std::string& filePath)
{
    Grid grid {};
    std::fstream file(filePath);
    if (!file) {
        printf("Failed to create the file at: %s\n", filePath.c_str());
        file.close();
        return;
    }

    std::set<Coord> dummy = antinodes; 
    for (int i = 0; i < NUM_ROWS; i++) { 
        std::vector<char> vec {};
        for (int j = 0; j < NUM_COLS; j++) {
            Coord check(i, j);
            dummy.insert(check);
            if (dummy.size() > antinodes.size()) {
                dummy.extract(check);
                vec.push_back('.');
            }  else vec.push_back('#');
        }
        grid.push_back(vec);
    }

    for (int i = 0; i < grid.size(); i++) {
        std::string line;
        for (int j = 0; j < grid[i].size(); j++) {
            line += grid[i][j];
        }
        file << line << std::endl;
    }

    file.close();
}

void checkBounds(Coord& check) 
{
    check.first = (check.first < 0 || check.first >= NUM_ROWS) ? -1 : check.first;
    check.second = (check.second < 0 || check.second >= NUM_COLS) ? -1 : check.second;
}

auto getAntinodes(const Coord& start, const Coord& end) -> std::pair<Coord, Coord>
{
    // vector AB = end - start
    Coord AB;
    AB.first = end.first - start.first;
    AB.second = end.second - start.second;

    std::pair<Coord, Coord> ret {};

    Coord toward;
    toward.first = AB.first + end.first;
    toward.second = AB.second + end.second;
    checkBounds(toward);

    Coord away;
    away.first = start.first - AB.first;
    away.second = start.second - AB.second;
    checkBounds(away);

    ret.first = toward;
    ret.second = away;

    return ret;
}

auto getAllAntinodes(const Coord& start, const Coord& end) -> std::vector<Coord>
{

    std::vector<Coord> ret{};
    ret.push_back(end);
    ret.push_back(start);
    // vector AB = end - start
    Coord AB;
    AB.first = end.first - start.first;
    AB.second = end.second - start.second;

    bool valid = true;
    Coord endCoord = end;
    while (valid) {
        Coord toward;
        toward.first = AB.first + endCoord.first;
        toward.second = AB.second + endCoord.second;
        checkBounds(toward);
        valid = (toward.first != -1) && (toward.second != -1);
        if (valid) ret.push_back(toward);
        endCoord = toward;
    }

    valid = true;
    Coord startCoord = start;

    while (valid) {
        Coord away;
        away.first = startCoord.first - AB.first;
        away.second = startCoord.second - AB.second;
        checkBounds(away);
        valid = (away.first != -1) && (away.second != -1);
        if (valid) ret.push_back(away);
        startCoord = away;
    }
    return ret;
}

bool bAllAntinodes = true;
Freq addAntinodes(const Freq& freq)
{
    std::fstream file("antinodes.txt");
    if (!file.is_open()) {
        printf("Unable to write to this file\n");
        file.close();
    }

    Freq withAntiNodes = freq;
    std::map<char, Coordinates>::const_iterator it = freq.begin();
    for (; it != freq.end(); it++) {
        for (const Coord& pair : it->second) {
            // for every coordinate here, lets compare to the other coordinates in this 
            std::string line;
            for (int i = 0; i < it->second.size(); i++) {
                if (it->second[i] == pair)
                    continue;
                if (bAllAntinodes) {
                    std::vector<Coord> antinodes = getAllAntinodes(pair, it->second[i]);
                    for( const auto& antinode : antinodes) {
                        withAntiNodes['#'].push_back(antinode);
                    }
                } 
                else {
                    std::pair<Coord, Coord> antinodes = getAntinodes(pair, it->second[i]);
                    if (antinodes.first.first != -1 && antinodes.first.second != -1) {
                        withAntiNodes['#'].push_back(antinodes.first);
                    }
                    if (antinodes.second.first != -1 && antinodes.second.second != -1) {
                        withAntiNodes['#'].push_back(antinodes.second);
                    }
                }
            }
        }
    }

    file.close();
    return withAntiNodes;
}

void writeToFile(const std::string& buffer, const std::string& filePath)
{
    std::fstream file(filePath);
    if (file.is_open()) {
        file << buffer << std::endl;
    }
    file.close();
}

int main(int argc, char** argv)
{
    Grid grid = parseFile("input.txt");
    printf("Width: %zu, Height: %zu\n", grid[0].size(), grid.size());
    Freq frequencies {};

    for(int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            char current = grid[i][j];
            if (current != '.') {
                frequencies[grid[i][j]].push_back(std::pair<int,int>(i,j));
            }
        }
    }

    Freq withAntiNodes = addAntinodes(frequencies);

    std::set<Coord> antinodes{};
    std::string buffer = "";
    size_t size = antinodes.size();
    for (const auto& pair : withAntiNodes['#']) {
        antinodes.insert(pair);
        if (size != antinodes.size()) {
            size = antinodes.size();
            std::string line = std::to_string(pair.first) + ", " + std::to_string(pair.second) + "\n";
            buffer += line;
        } else
            printf("n\n");
    }
    writeToFile(buffer, "norepeats.txt");
    printf("%zu\n", antinodes.size());

    populateAntinodes(antinodes, "antinodes.txt");
    return 0;
}
