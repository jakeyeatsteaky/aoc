#include <queue>
#include <vector>
#include <algorithm>
#include <stdio.h>
#include <fstream>
#include <sstream>
#include <cstdint>

void parseMem(const std::string& filePath, std::string& buf)
{
    std::fstream file(filePath);

    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            buf.append(line);
        }
    }
    file.close();
}

void parseMem2(const std::string& filePath, std::string& buf)
{
    std::fstream file(filePath, std::ios::in | std::ios::binary);
    if(!file)
        return;
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    buf.reserve(size);
    file.seekg(0, std::ios::beg);

    buf.assign((std::istreambuf_iterator<char>(file)),
                   std::istreambuf_iterator<char>());
}

#if 0
    Parse the corrupted memory
    find valid mul(X,Y) (1-3 digit numbers only)
    perform multiplications
    return sum of all valid operations
#endif

constexpr size_t MAX_VALID_LENGTH = 12;
constexpr size_t MIN_VALID_LENGTH = 6;
using bigint = long long;
int count = 0;
bigint gSum = 0;

bigint isValid(const std::string& str)
{
    // find the closing parentheses

    size_t rp = str.size()-1;   

    while (str[rp] != ')') {
        rp--;
        if(rp < 7)
            return 0;
    }

    size_t open_pos = str.find('(');
    size_t comma_pos = str.find(',');
    if (open_pos == std::string_view::npos || comma_pos == std::string_view::npos)
        return 0;
    open_pos++, comma_pos++;

    std::string num1 = (str.substr(open_pos, comma_pos - open_pos - 1));
    std::string num2 = (str.substr(comma_pos, rp - comma_pos));

    printf("%s x %s -- %d\n", num1.c_str(), num2.c_str(), count++);

    return std::stoi(num1) * std::stoi(num2);
}

void pushToFile(
        const std::string& find, 
        const std::string& filePath, 
        const std::string& buffer,
        std::vector<std::pair<size_t, bool>>& push,
        bool enable)
{
    std::fstream file(filePath);
    if (!file)
        return;

    size_t lp = 0;
    size_t pos = buffer.find(find, lp);

    while (pos != std::string_view::npos) {
        std::string ln = buffer.substr(pos, MAX_VALID_LENGTH);
        std::stringstream ss(ln);
        file << ss.rdbuf() << " -- " << pos << std::endl; 
        push.push_back(std::pair<size_t, bool>(pos, enable));
        lp = pos+1;
        pos = buffer.find(find, lp);
    }

    file.close();
}

std::vector<std::pair<size_t, bool>> throwaway{};
std::vector<std::pair<size_t, bool>> dovec{};
std::vector<std::pair<size_t, bool>> dontvec{};

bool process(std::queue<std::pair<size_t, bool>>& q, size_t currentPos, bool prevState)
{
    size_t nextStateChange = q.front().first;

    if (currentPos < nextStateChange) 
        return prevState;

    bool ret = q.front().second;
    q.pop();
    return ret;

}

int main(int argc, char** argv)
{
    std::string buf;
    parseMem("corrupted_mem.txt", buf);

    std::string buf2;
    parseMem2("corrupted_mem.txt", buf2);

    pushToFile("mul(", "output.txt", buf2, throwaway, true);
    pushToFile("do()", "do.txt", buf2, dovec, true);
    pushToFile("don't()", "dont.txt", buf2, dontvec, false);

    std::vector<std::pair<size_t, bool>> state_changes;
    state_changes.push_back(std::pair<size_t, bool>(0,true));
    for(int i = 0; i < dovec.size(); i++)
        state_changes.push_back(dovec[i]);

    for(int i = 0; i < dontvec.size(); i++)
        state_changes.push_back(dontvec[i]);

    std::sort(state_changes.begin(), state_changes.end());
    std::queue<std::pair<size_t, bool>> q{};

    for(int i = 0; i < state_changes.size(); i++)
        q.push(state_changes[i]);

    size_t lp = 0;
    size_t pos = buf2.find("mul(", lp);
    bool enabled = true;
    while (pos != std::string_view::npos) {
        std::string ln = buf2.substr(pos, MAX_VALID_LENGTH);
        enabled = process(q, pos, enabled);
        if (enabled) gSum += isValid(ln);
        lp = pos+1;
        pos = buf2.find("mul(", lp);
    }

    printf("File size: %zu\n", buf.size());
    printf("File size: %zu\n", buf2.size());
    printf("Sum: %lld\n", gSum);

    return 0;
}