#ifndef AOC_UTILITIES_HPP
#define AOC_UTILITIES_HPP

#include <chrono>
#include <string>

typedef enum {
    Invalid = -1,
    Upward = 0,
    Right,
    Left,
    Downward
} Direction;

std::string getDirStr(Direction dir)
{
    switch(dir)
    {
        case Direction::Upward:
            return "Upward";

        case Direction::Downward:
            return "Downward";

        case Direction::Left:
            return "Left";

        case Direction::Right:
            return "Right";

        case Direction::Invalid:
            return "Invalid";
    }
    return "";
}

class Timer
{
public:
    static Timer& Instance() {
        static Timer* instance = new Timer();
        return *instance;
    }

    void Start(const std::string& name = "") {
        if (name.empty())
            printf("\tTimer Start\n");
        else
            printf("\tTimer Start: %s\n", name.c_str());
        m_name = name;
        start = std::chrono::system_clock::now();
    }

    void End() {
        if (m_name.empty())
            printf("\tTimer Stop\n");
        else 
            printf("\tTimer Stop: %s\n", m_name.c_str());
        m_name = "";
        stop = std::chrono::system_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);

        printf("\t:: Timer :: Total Time Taken: %d microseconds\n", (int)duration.count());
    }

private:
    Timer() {}
    std::string m_name = "";
    std::chrono::time_point<std::chrono::high_resolution_clock> start;
    std::chrono::time_point<std::chrono::high_resolution_clock> stop;
};

#endif