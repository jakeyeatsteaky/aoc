#include <stdio.h>
#include <fstream>
#include <vector>
#include <string>
#include <cstddef>


#include "day4.hpp"
#include "util.hpp"

typedef enum {
    Invalid = -1,
    Up = 0,
    Down = 1,
    Left,
    Right,
    DiagUpRight,
    DiagUpLeft,
    DiagDownRight,
    DiagDownLeft
} Direction;

auto parseFile(const std::string& path) -> matrix
{
    matrix graph{};
    std::fstream file(path);
    int count = 0;
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::vector<char> inner {};
            for(int i = 0; i < line.size(); i++)
                inner.push_back(line[i]);
            graph.push_back(inner);
        }
    }
    return graph; 
}

void printNodes(matrix graph)
{
    for(int i = 0; i < graph.size(); i++) {
        for(int j = 0; j < graph[i].size(); j++)
            printf("%c ", graph[i][j]);
        printf("\n");
    }
}

char getExpected(char current)
{
    if (current == 'X')
        return 'M';
    if (current == 'M')
        return 'A';
    if (current == 'A')
        return 'S';
    if (current == 'S')
        return '!';
    else 
        return '?';
}
#if 0
. M . S . . . . . . 1
. . A . . M S M S . 1
. M . S . M A A . . 1
. . A . A S M S M . 1 
. M . S . M . . . . 0
. . . . . . . . . . 
S . S . S . S . S . 4
. A . A . A . A . .
M . M . M . M . M . 
. . . . . . . . . .

the A cannot be reused

Criteria for an X-MAS
    A is shared
    - From any given M, there must be another M in a + 
        pattern at a distance of 2
    - if there isnt
        skip
    
    - With a partner M
        From original M search left or right of parter for expected letters
        if valid
            search from partner M for expected letters
                check if A is shared
                    if yes, inc
#endif
int getNextPos(const matrix& graph, 
                size_t curRow, 
                size_t curCol, 
                size_t& nextRow, 
                size_t& nextCol, 
                Direction dir)
{
    switch (dir)
    {
        case Up:
        {
            nextRow = (curRow != 0) ? curRow - 1 : curRow;
            nextCol = curCol;
            if (nextRow == curRow)
                return -1;
            break;
        }

        case Down:
        {
            nextRow = (curRow != graph.size() - 1) ? curRow + 1 : curRow;
            nextCol = curCol;
            if (nextRow == curRow)
                return -1;
            break;
        }

        case Left:
        {
            nextRow = curRow;
            nextCol = (curCol != 0) ? curCol - 1 : curCol;
            if (nextCol == curCol)
                return -1;
            break;
        }

        case Right:
        {
            nextRow = curRow;
            nextCol = (curCol != graph[curRow].size() - 1) ? curCol + 1 : curCol;
            if (nextCol == curCol)
                return -1;
            break;
        }

        case DiagUpLeft:
        {
            nextRow = (curRow != 0) ? curRow - 1 : curRow;
            nextCol = (curCol != 0) ? curCol - 1 : curCol;
            if ( (nextCol == curCol) || (nextRow == curRow))
                return -1;
            break;
        }

        case DiagUpRight:
        {
            nextRow = (curRow != 0) ? curRow - 1 : curRow;
            nextCol = (curCol != graph[curRow].size() - 1) ? curCol + 1 : curCol;      
            if ( (nextCol == curCol) || (nextRow == curRow))
                return -1;
            break;
        }

        case DiagDownLeft:
        {
            nextRow = (curRow != graph.size() - 1) ? curRow + 1 : curRow;
            nextCol = (curCol != 0) ? curCol - 1 : curCol;
            if ( (nextCol == curCol) || (nextRow == curRow))
                return -1;
            break;
        }

        case DiagDownRight:
        {
            nextRow = (curRow != graph.size() - 1) ? curRow + 1 : curRow;
            nextCol = (curCol != graph[curRow].size() - 1) ? curCol + 1 : curCol;
            if ( (nextCol == curCol) || (nextRow == curRow))
                return -1;
            break;
        }

        case Invalid:
            return -1;
    }
    return 0;
}



void increment(int& inc, const std::string& direction, size_t row, size_t col)
{
    inc++;
    printf("Valid @: %zu, %zu %s\n", row, col, direction.c_str());
}

bool search(const matrix& graph, size_t row, size_t col, Direction dir)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t nextRow, nextCol;
    int ret = getNextPos(graph, row, col, nextRow, nextCol, dir);
    if (ret < 0)
        return false;
    char nextLetter = graph[nextRow][nextCol];
   // printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return search(graph, nextRow, nextCol, dir);
    else return false;
}

void findXmas(const matrix& graph_full, int inc)
{
    for (int i = 0; i < graph_full.size(); i++) {
        for (int j = 0; j < graph_full[i].size(); j++) {
            if (graph_full[i][j] == 'X') {
                if(search(graph_full, i, j, Direction::Up))
                    increment(inc, "Up", i,j);
                if(search(graph_full, i, j, Direction::Down))
                    increment(inc, "Down", i,j);
                if(search(graph_full, i, j, Direction::Left))
                    increment(inc, "Left", i,j);
                if(search(graph_full, i, j, Direction::Right))
                    increment(inc, "Right", i,j);
                if(search(graph_full, i, j, Direction::DiagUpLeft))
                    increment(inc, "UpLeft", i,j);
                if(search(graph_full, i, j, Direction::DiagUpRight))
                    increment(inc, "UpRight", i,j);
                if(search(graph_full, i, j, Direction::DiagDownLeft))
                    increment(inc, "DownLeft", i,j);
                if(search(graph_full, i, j, Direction::DiagDownRight))
                    increment(inc, "DownRight", i,j);
            }
        } 
    }
}

bool neighboringM(matrix& graph, size_t row, size_t col, Direction dir)
{
    bool ret = false;
    switch(dir)
    {
        case Direction::Up:
        {
            if (row > 1) {
                size_t checkRow = row - 2;
                ret = graph[checkRow][col] == 'M';
            }
            break;
        }

        case Direction::Down:
        {
            if (row < graph.size()-2) {
                size_t checkRow = row + 2;
                ret = graph[checkRow][col] == 'M';
            }
            break;
        }

        case Direction::Right:
        {
            if (col < graph[row].size()-2) {
                size_t checkCol = col + 2;
                ret = graph[row][checkCol] == 'M';
            }
            break;
        }

        case Direction::Left:
        {
            if (col > 1) {
                size_t checkCol = col - 2;
                ret = graph[row][checkCol] == 'M';
            }
            break;
        }

        default:
            break;
    }

    return ret;
}

# if 0
    Valid Mas in the Up direction entails:
        -- AS in the UpRight or UpLeft Direction
        -- if UpRight, the from neighbor, AS in the 
#endif

void validMas(matrix& graph, const size_t row, const size_t col, const Direction dir, int& inc)
{
    if (row == 8)
        printf(".");
    switch(dir)
    {
        case Direction::Up: // if the neighboring M is above, from row,col check upright, upLeft.  from new, check downright, downleft
        {
            // up right
            bool checkNeighbor = false;
            if ((row > 0) && (col < graph[row].size()-1)) {
                size_t aRow = row - 1;
                size_t aCol = col + 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow > 0) && (aCol < graph[aRow].size()-1)) {
                        size_t og_sRow = aRow - 1;
                        size_t og_sCol = aCol + 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }

            // down right
            if (checkNeighbor) {
                size_t neighborRow = row - 2;
                size_t neighborCol = col;
                if ((neighborRow < graph.size()-1) && (neighborCol < graph[row].size()-1)) {
                    size_t neighbor_aRow = neighborRow + 1;
                    size_t neighbor_aCol = neighborCol + 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow < graph.size()-1) && (neighbor_aCol < graph[neighbor_aRow].size()-1)) {
                            size_t neighbor_sRow = neighbor_aRow + 1;
                            size_t neighbor_sCol = neighbor_aCol + 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nUP: Upright Downright\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }

            // up left
            checkNeighbor = false;
            if ((row > 0) && (col > 0)) {
                size_t aRow = row - 1;
                size_t aCol = col - 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow > 0) && (aCol > 0)) {
                        size_t og_sRow = aRow - 1;
                        size_t og_sCol = aCol - 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }
            
            if (checkNeighbor) {
                size_t neighborRow = row - 2;
                size_t neighborCol = col;
                // down left
                if ((neighborRow < graph.size()-1) && (neighborCol > 0)) {
                    size_t neighbor_aRow = neighborRow + 1;
                    size_t neighbor_aCol = neighborCol - 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow < graph.size()-1) && (neighbor_aCol > 0)) {
                            size_t neighbor_sRow = neighbor_aRow + 1;
                            size_t neighbor_sCol = neighbor_aCol - 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nUP: Upleft downleft\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }

            break;
        }

        case Direction::Down:
        {
           // down right  
            bool checkNeighbor = false;
            if ((row < graph.size()-1) && (col < graph[row].size()-1)) {
                size_t aRow = row + 1;
                size_t aCol = col + 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow < graph.size()-1) && (aCol < graph[aRow].size()-1)) {
                        size_t og_sRow = aRow + 1;
                        size_t og_sCol = aCol + 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }

            // up right --
            if (checkNeighbor) {
                size_t neighborRow = row + 2;
                size_t neighborCol = col;
                if ((neighborRow > 0) && (neighborCol < graph[row].size()-1)) {
                    size_t neighbor_aRow = neighborRow - 1;
                    size_t neighbor_aCol = neighborCol + 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow > 0) && (neighbor_aCol < graph[neighbor_aRow].size()-1)) {
                            size_t neighbor_sRow = neighbor_aRow - 1;
                            size_t neighbor_sCol = neighbor_aCol + 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nDOWN: downright upright\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }

            // down left
            checkNeighbor = false;
            if ((row < graph.size()-1) && (col > 0)) {
                size_t aRow = row + 1;
                size_t aCol = col - 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow < graph.size()-1) && (aCol > 0)) {
                        size_t og_sRow = aRow + 1;
                        size_t og_sCol = aCol - 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }
            
            if (checkNeighbor) {
                size_t neighborRow = row + 2;
                size_t neighborCol = col;
                // up left
                if ((neighborRow > 0) && (neighborCol > 0)) {
                    size_t neighbor_aRow = neighborRow - 1;
                    size_t neighbor_aCol = neighborCol - 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow > 0) && (neighbor_aCol > 0)) {
                            size_t neighbor_sRow = neighbor_aRow - 1;
                            size_t neighbor_sCol = neighbor_aCol - 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nDOWN: downleft upleft\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }
            break;
        }

        case Direction::Right:
        {
            // up right
            bool checkNeighbor = false;
            if ((row > 0) && (col < graph[row].size()-1)) {
                size_t aRow = row - 1;
                size_t aCol = col + 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow > 0) && (aCol < graph[aRow].size()-1)) {
                        size_t og_sRow = aRow - 1;
                        size_t og_sCol = aCol + 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }

            // up left
            if (checkNeighbor) {
                size_t neighborRow = row;
                size_t neighborCol = col + 2;
                if ((neighborRow > 0) && (neighborCol > 0)) {
                    size_t neighbor_aRow = neighborRow - 1;
                    size_t neighbor_aCol = neighborCol - 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow > 0) && (neighbor_aCol > 0)) {
                            size_t neighbor_sRow = neighbor_aRow - 1;
                            size_t neighbor_sCol = neighbor_aCol - 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nRIGHT: upright upleft\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }

            // down right
            checkNeighbor = false;
            if ((row < graph.size()-1) && (col < graph[row].size()-1)) {
                size_t aRow = row + 1;
                size_t aCol = col + 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow < graph.size()-1) && (aCol < graph[aRow].size()-1)) {
                        size_t og_sRow = aRow + 1;
                        size_t og_sCol = aCol + 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }
            
            if (checkNeighbor) {
                size_t neighborRow = row;
                size_t neighborCol = col + 2;
                // down left
                if ((neighborRow < graph.size()-1) && (neighborCol > 0)) {
                    size_t neighbor_aRow = neighborRow + 1;
                    size_t neighbor_aCol = neighborCol - 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow < graph.size()-1) && (neighbor_aCol > 0)) {
                            size_t neighbor_sRow = neighbor_aRow + 1;
                            size_t neighbor_sCol = neighbor_aCol - 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nRIGHT: downright downleft\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }
            break;
        }

        case Direction::Left:
        {
            bool checkNeighbor = false;
            // up left
            if ((row > 0) && (col > 0)) {
                size_t aRow = row - 1;
                size_t aCol = col - 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow > 0) && (aCol > 0)) {
                        size_t og_sRow = aRow - 1;
                        size_t og_sCol = aCol - 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }

            // up right
            if (checkNeighbor) {
                size_t neighborRow = row;
                size_t neighborCol = col - 2;
                if ((neighborRow > 0) && (neighborCol < graph[row].size()-1)) {
                    size_t neighbor_aRow = neighborRow - 1;
                    size_t neighbor_aCol = neighborCol + 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow > 0) && (neighbor_aCol < graph[neighbor_aRow].size()-1)) {
                            size_t neighbor_sRow = neighbor_aRow - 1;
                            size_t neighbor_sCol = neighbor_aCol + 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nEFT: upleft upright\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }

            // down left
            checkNeighbor = false;
            if ((row < graph.size()-1) && (col > 0)) {
                size_t aRow = row + 1;
                size_t aCol = col - 1;
                if (graph[aRow][aCol] == 'A') {
                    if ((aRow < graph.size()-1) && (aCol > 0)) {
                        size_t og_sRow = aRow + 1;
                        size_t og_sCol = aCol - 1;
                        if (graph[og_sRow][og_sCol] == 'S') {
                            checkNeighbor = true;
                        }
                    }
                }
            }
            
            if (checkNeighbor) {
                size_t neighborRow = row;
                size_t neighborCol = col - 2;
                // down right
                if ((neighborRow < graph.size()-1) && (neighborCol < graph[neighborRow].size()-1)) {
                    size_t neighbor_aRow = neighborRow + 1;
                    size_t neighbor_aCol = neighborCol + 1;
                    if (graph[neighbor_aRow][neighbor_aCol] == 'A') {
                        if ((neighbor_aRow < graph.size()-1) && (neighbor_aCol < graph[neighborRow].size()-1)) {
                            size_t neighbor_sRow = neighbor_aRow + 1;
                            size_t neighbor_sCol = neighbor_aCol + 1;
                            if (graph[neighbor_sRow][neighbor_sCol] == 'S') {
                                inc += 1;
                                graph[neighbor_aRow][neighbor_aCol] = 'a';
                                printf("Valid at %zu, %zu and %zu, %zu\nLEFT: downleft downright\n", row, col, neighborRow, neighborCol);
                            }
                        }
                    }
                }
            }
            break;
        }

        default:
            break;
    }
}

int main(int argc, char** argv)
{
    int inc = 0;
    matrix graph = parseFile("puzzle_full.txt");
    matrix graph_ = parseFile("puzzle.txt");

    // part 1
    //findXmas(graph_full, inc);

    int inc_part2 = 0;

    for (int i = 0; i < graph.size(); i++) {
        for (int j = 0; j < graph[i].size(); j++) {
            if (graph[i][j] == 'M') {
                if (neighboringM(graph, i, j, Direction::Left))
                    validMas(graph, i, j, Direction::Left, inc_part2);
                if (neighboringM(graph, i, j, Direction::Right))
                    validMas(graph, i, j, Direction::Right, inc_part2);
                if (neighboringM(graph, i, j, Direction::Up))
                    validMas(graph, i, j, Direction::Up, inc_part2); 
                if (neighboringM(graph, i, j, Direction::Down))
                    validMas(graph, i, j, Direction::Down, inc_part2);
                    
            }
        } 
    }



    printf("Total num XMAS: %d\n", inc);
    printf("Total num XMAS, pt. 2: %d\n", inc_part2); // 1902 too high

    return 0;
}