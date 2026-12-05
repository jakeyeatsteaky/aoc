#include <stdio.h>
#include <cmath>
#include <cassert>
#include <vector>
#include <fstream>
#include <algorithm>

using bigint = long long;

#if 0
    Pair the smallest number in the left list with the smallest number in the right list 
    Carry that out for each next smallest number in each list
    get the distance between pairs 
    sum them
    what is the total distance between each list?
#endif //end if0

int part_one(const std::string& input, std::vector<int>& first_vect, std::vector<int>& second_vect)
{
    std::ifstream file(input);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            size_t breakPos = line.find(" ");
            int first = std::stoi(line.substr(0, breakPos));
            int second = std::stoi(line.substr(breakPos+1, line.size()));

            first_vect.push_back(first);
            second_vect.push_back(second);
        }
    }

    file.close();
    
    std::sort(first_vect.begin(), first_vect.end());
    std::sort(second_vect.begin(), second_vect.end());

    assert(first_vect.size() == second_vect.size());

    int sum = 0;
    for(size_t i = 0; i < first_vect.size(); i++) {
        sum += (abs(first_vect.at(i) - second_vect.at(i)));
    }

    return sum;
}

#if 0
    sum up (left_list_number * freq_Occur_in_right_list)
#endif //end if0

int part_two(const std::vector<int>& first_vect, const std::vector<int>& second_vect)
{
    int size = (int)first_vect.size();

    bigint similarity = 0;
    for(int i = 0; i < size; i++)
    {
        int count = 0;
        for(int j = 0; j < second_vect.size(); j++) {
            if (first_vect[i] == second_vect[j])
                count++;
        }
        similarity += (first_vect[i] * count);
    }

    return similarity;
}


int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv)
{

    std::vector<int> first_vect{};
    std::vector<int> second_vect{};

    int sum = part_one("input.txt", first_vect, second_vect);
    printf("Summed distance: %d\n", sum);

    int similarity = part_two(first_vect, second_vect);
    printf("Similarity Score: %d\n", similarity);

    return 0;
}