# aoc
Advent of Code solutions

# 2026

### Build instructions:

```bash
cd AdventOfCode_2026
cmake --preset=<platform>
cmake --build <build_dir> --target run
```

### Specify which day to build 
The Cmake file uses an option to select which day's TU to build.

These should all be mutually exclusive.

It's janky, just check the CMakeCache.txt in the build artifacts
and double check which day you're actually building.

### Generate a new day dir
```bash
# only tested on unix
# from repo root
cd AdventOfCode_2026
npm install
node generate_new_day.js # creates next default day

# create a specific day
node generate_new_day.js <int_day>
```

# 2024
I didn't use cmake, just build the TU as is