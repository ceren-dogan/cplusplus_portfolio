# CMake Build Fix: Undefined Reference & Missing Threading Link

**Service:** Visual Studio & CMake Troubleshooting (build failures, linker errors, dependency integration)

## The problem (as reported by a client)

A small multi-target project (a `mathutils` static library + an `app` executable that uses `std::thread`) failed to link with:

```
/usr/bin/ld: CMakeFiles/app.dir/src/main.cpp.o: in function `...':
main.cpp:(.text+0x64): undefined reference to `mathutils::sumRange(long long, long long)'
collect2: error: ld returned 1 exit status
```

This is one of the most common CMake tickets: the code compiles fine, but linking fails, and the error message doesn't point at the actual misconfiguration.

## Diagnosis

Looking at the top-level `CMakeLists.txt`, two things were missing:

1. **`add_subdirectory(src/mathutils)` was never called.** The library's own `CMakeLists.txt` was correct in isolation, but nothing in the build ever pulled it into the project, so `mathutils.cpp` was never compiled into anything — hence "undefined reference" at link time even though the header was found fine (the `#include` worked because it resolved as a relative path).
2. **No `target_link_libraries` for the threading library.** `std::thread` requires linking against the platform's threading implementation (`pthread` on Linux). Hardcoding `-lpthread` is also fragile across platforms/compilers — the portable fix is `find_package(Threads REQUIRED)` + `Threads::Threads`.

## The fix

```cmake
# Actually build the mathutils target
add_subdirectory(src/mathutils)

# Portable way to link the platform threading library
find_package(Threads REQUIRED)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE mathutils Threads::Threads)
```

Plus, inside `src/mathutils/CMakeLists.txt`:

```cmake
target_include_directories(mathutils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
```

so any target linking against `mathutils` automatically gets the right include path — no more guessing relative include paths from other files.

## Result

```
$ cmake .. && make
-- Found Threads: TRUE
[ 25%] Building CXX object src/mathutils/CMakeFiles/mathutils.dir/mathutils.cpp.o
[ 50%] Built target mathutils
[100%] Built target app

$ ./app
Sum: 500000500000
```

Clean configure, clean build, correct output.

## Files

- `before/` — original project as received (fails to link)
- `after/` — fixed project (builds and runs correctly)

## How to reproduce

```bash
cd before && mkdir build && cd build && cmake .. && make   # fails: undefined reference
cd ../../after && mkdir build && cd build && cmake .. && make && ./app  # works
```
