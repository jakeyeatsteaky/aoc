#include <stdio.h>
#include <cstdint>
#include <vector>
#include <fstream>

#ifdef prompt
    parse the first and last digit of the line.
    concatenate them
    return the sum

    solve:
        - parse each line from the data into a vector of strings
        - two pointer method on the string
            - if its a char, continue.  if num, return
        - concat
        - stoi
        - sum
#endif

struct SomeStruct
{
    int thing;
    int thing2;
    int data;
};

void function(SomeStruct& s, int a, int b, int c)
{
    SomeStruct s2 = {
        .thing = a,
        .thing2 = b,
        .data = c
    };

    s = s2;
}

uint32_t reverseDigits(uint32_t n)
{
    uint32_t ret = 0; // Initialize ret to 0
    for (int i = 0; i < 32; i++) {
        // Get the least significant bit of n
        ret <<= 1; // Shift ret to the left to make space for the next bit
        ret |= (n & 1); // Add the least significant bit of n to ret
        n >>= 1; // Shift n to the right to process the next bit
    }
    return ret;
    // uint64_t ret = 1;
    // while (n) {
    //     int push = (n & 0b1);
    //     ret += push;
    //     ret <<= 1;
    //     n >>= 1;
    // }

    // uint32_t final = ret & 0xFFFFFFFF;
    // return final;
}

void parse_data(std::vector<std::string>& data, const char* path)
{
    std::fstream file(path, std::ios_base::in);
    if (file) {
        std::string line;
        while (std::getline(file, line)) {
            data.push_back(line);
        }
    }
}

bool isNum(const char c)
{
    int num = static_cast<int>(c);
    if (num >= 48 && num <= 57) {
        return true;
    }
    return false;
}

void find_digits(const std::string& line, int& valToAdd)
{
    std::string left_val("");
    std::string right_val("");
    size_t lp = 0;
    size_t rp = line.size();
    bool inc_left = true;
    bool dec_right = true;
    while (lp <= rp) {
        if (inc_left && isNum(line[lp])) {
            inc_left = false;
            left_val = line[lp];   
        }

        if (dec_right && isNum(line[rp])) {
            dec_right = false;
            right_val = line[rp];
        }

        lp = (inc_left) ? lp+1 : lp;
        rp = (dec_right) ? rp-1 : rp;

        if (!inc_left && !dec_right)
            break;
    }

    std::string num = left_val + right_val;
    valToAdd = std::stoi(num);
}

int main (int argc, char** argv)
{
    std::vector<std::string> calibration_data{};
    parse_data(calibration_data, "calibration_data.txt");
    
    int sum = 0;
    for (const auto& line : calibration_data) {
        int valToAdd = 0;
        find_digits(line, valToAdd);
        //printf("%d\n", valToAdd);
        sum += valToAdd;
    }

    printf("%d", sum);
    reverseDigits(0b00000010100101000001111010011100);


    return 0;
}