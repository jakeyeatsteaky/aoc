#include <stdio.h>
#include <vector>
#include <fstream>
#include <set>
#include <map>

#include "AOC_Utilities.hpp"

#define WELCOME_BACK_START_HERE 0

#if WELCOME_BACK_START_HERE
    Some ways to make this solution better.  It takes about a minute for part 2

    Regardless, basically part 2 I look through every possible position on the map and place an obstruction there
    then I run the part 1 simulation and try to detect if theres a loop

    An easier way to check for loops (rather thanb incrementing a map key balue) would be
    to check if the guard revisits the same spot **facing the same direction**


    Future todo -- this problem lends itself to graph traversal.  maybe look into creating 
    the guard map as a graph and implementing a cycle detection algorithm

#endif

#if 0 // part 1
    . -> just pathway
    ^ -> the guard, facing up
#->any kind of obstruction

    Guard rules: 
        if there is something directly in front of you, turn right 90 degrees
        else take a step forward
    
    The guard will eventually leave the area

    Return how many distinct position the guard will visit before leaving the mapped area

    [x] parse data into virtual memory (vec of vec)
    [x] get the starting location of the guard

    Algorithm:
        if exiting map: exit
        if nothing in front: step++
        else turn 90 degrees

    For handling checking for only distinct locations:
        put everything in a std::set.  Check the set.size().  if the size did not ++, then it is not distinct.
        In fact, just put everything in the set and return set.size() at the end

#endif

#if 0 // part 2
    The goal is to place a single obstruction to create a loop of the guard patrol without getting stuck
        Need to know all possible positions for such an obstruction
            (cannot be placed at the start position)

        How many different positions for the obstruction would lead to a loop?

        Things to look up --> pathfinding?  there are some mathmatical sequences that always return to loop, maybe that applies here

        this might take too long, but I could just place an obstacle at every point in the map, then check if the guard leaves.

        But how to check if there is a loop?

        TODO!
            [x] Make this Timer thing in the util so I can just get an idea for speed of some solutions
        

    1) Get the possible spots vector (a list of points where its '.')
    2) for every spot in possible spots, place an obstruction there and run the simulation.
    3) Assess the simulation:
        As the guard traverses, store each of the guards locations in a std::set<Coordinate>. If the set.size() did not __glibcxx_requires_can_increment
        (meaning the guards spot is non-unique), then add that coordinate to a map.  
        My method of detecting if a loop occurs is by checking the map to see if any repeated Coordinate freqwuencty > 5

#endif

using Grid2D = std::vector<std::vector<char>>;
using Coordinate = std::pair<size_t, size_t>;
using Repeated = std::map<Coordinate, int>;

auto parseMap(const std::string &filePath) -> Grid2D
{
    Grid2D map{};
    std::fstream fileStream(filePath);
    std::string line;
    while (std::getline(fileStream, line))
    {
        std::vector<char> inner{};
        for (int i = 0; i < line.size(); i++)
        {
            inner.push_back(line[i]);
        }
        map.push_back(inner);
    }
    return map;
}

Coordinate getStartingPosition(Grid2D &map, Direction &startingDirection)
{
    Coordinate ret(0, 0);
    for (size_t i = 0; i < map.size(); i++)
    {
        for (size_t j = 0; j < map[i].size(); j++)
        {
            if (map[i][j] != '.' && map[i][j] != '#')
            {
                ret.first = i;
                ret.second = j;

                if (map[i][j] == '^')
                    startingDirection = Direction::Upward;
                else if (map[i][j] == '>')
                    startingDirection = Direction::Right;
                else if (map[i][j] == 'V')
                    startingDirection = Direction::Downward;
                else if (map[i][j] == '<')
                    startingDirection = Direction::Left;

                map[i][j] = '.';
            }
        }
    }

    return ret;
}

static int count = 0;
bool printDebug = false;
Direction guardSearch(Coordinate &guardPos, const Grid2D &map, const Direction currentDirection)
{
    Direction nextDirection = Direction::Invalid;
    std::string directionStr = getDirStr(currentDirection);
    if (printDebug) printf("(%d) Guard at (%zu, %zu), searching %s\n", ++count, guardPos.first, guardPos.second, directionStr.c_str());

    switch (currentDirection)
    {
    case Direction::Upward:
    {
        size_t nextX = guardPos.first - 1;
        size_t nextY = guardPos.second;

        if ((int)nextX < 0)
            return nextDirection;

        char obstacle = map[nextX][nextY];

        if (obstacle == '.')
        {
            guardPos.first = nextX;
            guardPos.second = nextY;
            nextDirection = currentDirection;
        }

        else if (obstacle == '#')
        {
            // position doesnt change
            nextDirection = Direction::Right;
        }

        break;
    }

    case Direction::Right:
    {
        size_t nextX = guardPos.first;
        size_t nextY = guardPos.second + 1;

        if (nextY > map[nextX].size() - 1)
            return nextDirection;

        char obstacle = map[nextX][nextY];

        if (obstacle == '.')
        {
            guardPos.first = nextX;
            guardPos.second = nextY;
            nextDirection = currentDirection;
        }

        else if (obstacle == '#')
        {
            // position doesnt change
            nextDirection = Direction::Downward;
        }
        break;
    }

    case Direction::Downward:
    {
        size_t nextX = guardPos.first + 1;
        size_t nextY = guardPos.second;

        if (nextX > map.size() - 1)
            return nextDirection;

        char obstacle = map[nextX][nextY];

        if (obstacle == '.')
        {
            guardPos.first = nextX;
            guardPos.second = nextY;
            nextDirection = currentDirection;
        }

        else if (obstacle == '#')
        {
            // position doesnt change
            nextDirection = Direction::Left;
        }
        break;
    }

    case Direction::Left:
    {
        size_t nextX = guardPos.first;
        size_t nextY = guardPos.second - 1;

        if ((int)nextY < 0)
            return nextDirection;

        char obstacle = map[nextX][nextY];

        if (obstacle == '.')
        {
            guardPos.first = nextX;
            guardPos.second = nextY;
            nextDirection = currentDirection;
        }

        else if (obstacle == '#')
        {
            // position doesnt change
            nextDirection = Direction::Upward;
        }
        break;
    }

    case Direction::Invalid:
    {
        break;
    }
    }

    return nextDirection;
}

constexpr int LOOP_NUMBER = 5;

bool guardSimulation(const Grid2D& map, const Coordinate& startPos, const Direction starting_direction)
{
    Grid2D guard_map = map;
    Coordinate guard_pos = startPos;
    Direction currentDirection = starting_direction;
    Repeated repeated {};
    std::set<Coordinate> positions{};
    size_t previousSize = positions.size();
    
    bool keepSearching = true;
    while (keepSearching)
    {
        
        Direction nextDirection = guardSearch(guard_pos, guard_map, currentDirection);
        if (nextDirection == Direction::Invalid)
        {
            keepSearching = false;
        }
        else
        {
            currentDirection = nextDirection;
            positions.insert(guard_pos);
            if(previousSize == positions.size()) {
                repeated[guard_pos]++;
            }
            previousSize = positions.size();

            if (repeated.find(guard_pos) != repeated.end()) {
                if (repeated[guard_pos] > LOOP_NUMBER)
                    return true;
            }
        }
    }

    if (printDebug) printf("%d\n", (int)positions.size());
    return false;
}

int main(int argc, char **argv)
{
    Grid2D guard_map = parseMap("input.txt");
    Direction startingDirection;
    Coordinate startPos = getStartingPosition(guard_map, startingDirection);
    Timer::Instance().Start("Part 1");
    guardSimulation(guard_map, startPos, startingDirection);
    Timer::Instance().End();

    Timer::Instance().Start();
    Repeated repeated{}; // frequency, coordinate
    int loopCount = 0;
    for(int i = 0; i < guard_map.size(); i++) {
        for(int j = 0; j < guard_map[i].size(); j++) {
            if (guard_map[i][j] == '.') {
                if (i == startPos.first && j == startPos.second) // Cant put an obstacle where the guard starts
                    continue;
                Grid2D map_copy = guard_map;
                map_copy[i][j] = '#';

                bool causesLoop = guardSimulation(map_copy, startPos, startingDirection);
                if (causesLoop)
                    loopCount++;
            }
        }
    }
    Timer::Instance().End();
    return 0;
}