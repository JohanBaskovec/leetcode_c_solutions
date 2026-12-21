Hand-written solutions for LeetCode in C.

Only AI I've used is:
- Claude to setup the project: CMakeLists.txt, CMakePresets.json
- Claude for the initial include/test.h (about 60 lines)
- AI results at the top of Google when googling stuff ¯\_(ツ)_/¯

To run, install clang (version >=18):
```
cmake --preset dev
cmake --build build -t run_62           # build and run tests of problem 62
cmake --workflow --preset dev           # configure, build and test everything
```

To detect new folders without having to run `cmake --preset dev`:

```
apt install ninja-build
```

To run sanitizers:

```
apt install libclang-rt-{your_clang_version}-dev
```
