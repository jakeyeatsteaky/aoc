# aoc
Advent of Code solutions

# 2026
Build instructions:

```bash
cd AdventOfCode_2026
cmake --preset=<platform>
cmake --build <build_dir> --target run
```

The Cmake file uses an option to select which day's TU to build.

These should all be mutually exclusive.

It's janky, just check the CMakeCache.txt in the build artifacts
and double check which day you're actually building.

# 2024
I didn't use cmake, just build the TU as is