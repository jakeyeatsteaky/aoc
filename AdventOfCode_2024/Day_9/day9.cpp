#include <stdio.h>
#include <cstdlib>
#include <vector>
#include <fstream>

#ifdef PART_ONE
A number where digits are alternating : num_block_file : free_space : num_block_file : free_space 12345 1 block file 2 blocks free space 3 block file etc.

trying to make more contiguous free spac
move from the end to the next free block 0..111....22222 02.111....2222. 022111....222.. 0221112...22... 02211122..2.... 022111222.....
calculate checksum : multiple each position with the file number it contain
                         Puzzle input is the disk map.This is the coded format to represent files and free spac
                        [x] import the diskma
                        [] generate the actual layout array : 12345 -- 0..111...2222
                        [] compaction : 022111222.....
                        [] calculate checksum : sum of(idx of that array *value at that place)

SECOND ATTEMPT -- 15520617589959 TOO HIGH
THIRD ATTEMPT --  6607239990971 
                  6607511588935   
FIRST ATTEMPT --  388039643 TOO LOW -- You need to recursively do this because there are gaps

6607511583593 -- correct but I had to hack it.  
    last few digits of the compacted array: 5343_50839 5342_50840 . 5342_50842 .......
#endif

auto generateLayout(const std::vector<int>& vec) -> std::vector<int>
{
    std::vector<int> ret {};

    int idx = 0;
    for (int i = 0; i < vec.size(); i++) {
        bool isFile = (i % 2 == 0);
        int frequency = vec[i];
        for (int j = 0; j < frequency; j++) {
            if (isFile) {
                ret.push_back(idx);
            } else {
                ret.push_back(-1);
              }
        }
        idx += (isFile) ? 1 : 0;
    }
    return ret;
}

void printLayout(const std::vector<int>& layout)
{
    std::string line ("");
    for (int i = 0; i < layout.size(); i++) {
        if (layout[i] < 0) {
            line += '.';
        }
        else {
            line += (std::to_string(layout[i]) + "_" + std::to_string(i) + " ");
        }
    }
    printf("%s\n", line.c_str());
}

void compaction(std::vector<int>& layout)
{
    std::vector<int> copy = layout;
    size_t lp = 0;
    size_t rp = layout.size() - 1;
    int count = 0;
    bool conditions = true;
    while (conditions) {
        conditions =   (lp < rp) && 
                        (rp > 0) &&
                        (lp < layout.size()) ;
        int current = layout[lp];
        bool isEmpty = (current == -1);
        if (isEmpty) {
            while (layout[rp] == -1 || layout[rp] == -2) {
                rp--;
            }
            if (layout[rp] == -2)
                printf("This shouldnt happen\n");
            layout[lp] = layout[rp];
            layout[rp] = -2;
        } 
        lp++;
    }
}

size_t calcChecksum(const std::vector<int>& layout)
{
    size_t checksum = 0;
    for (int i = 0; i < layout.size(); i++) {
        if (layout[i] == -2)   return checksum;
        if (layout[i] == -1) {
            printf("THIS SHOULDNT BE HAPPENING\n");
            continue;
        }
        checksum += (i * layout[i]);
    }
    return checksum;
}

void writeToFile(const std::vector<int>& vec, const std::string& filePath)
{
    std::fstream vertical(filePath);
    if (!vertical)
        return;
    for (int i = 0; i < vec.size(); i++) {
        if (vec[i] == -1) vertical << "." << std::endl;
        else if (vec[i] == -2) vertical << "x" << std::endl;
        else vertical << std::to_string(vec[i]) << std::endl;
    }
    vertical.close();
}

int main(int argc, char **argv)
{
    std::vector<int> hugeVector{};
    std::fstream file("input.txt");
    if (!file)
    {
        file.close();
        return -1;
    }

    std::string line;
    while (std::getline(file, line))
    {
        for (int i = 0; i < line.size(); i++)
        {
            char c = line[i] - '0';
            hugeVector.push_back(c);
        }
    }
    file.close();

    writeToFile(hugeVector, "hugevec.txt");
    std::vector<int> layout = generateLayout(hugeVector);
    writeToFile(layout, "layout.txt");
    printLayout(layout);
    compaction(layout);
    printf("_________________________________________________________________\n");
    writeToFile(layout, "layout_compacted.txt");
    printLayout(layout);
    size_t checksum = calcChecksum(layout);
    printf("%zu\n", checksum);
    return 0;
}