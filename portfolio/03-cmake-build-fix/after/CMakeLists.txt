cmake_minimum_required(VERSION 3.10)
project(OrderProcessor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# FIX 1: mathutils is now added as a real subdirectory/target, so it
# gets built and its headers become available via its own
# target_include_directories().
add_subdirectory(src/mathutils)

# FIX 2: std::thread needs the platform threading library. find_package
# locates it correctly across Linux/Windows/macOS instead of hardcoding
# "-lpthread" (which doesn't work on every platform/compiler).
find_package(Threads REQUIRED)

add_executable(app src/main.cpp)

# FIX 3: explicit, scoped linking. PRIVATE keeps these dependencies
# from leaking to anything that might link against "app" itself.
target_link_libraries(app PRIVATE mathutils Threads::Threads)
