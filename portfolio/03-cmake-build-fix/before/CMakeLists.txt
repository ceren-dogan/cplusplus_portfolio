cmake_minimum_required(VERSION 3.10)
project(OrderProcessor CXX)

set(CMAKE_CXX_STANDARD 17)

# BUG: mathutils is never added as a subdirectory, so its library
# target doesn't exist, its headers aren't on the include path, and
# it never gets built or linked.
add_executable(app src/main.cpp)

# BUG: std::thread requires linking against the platform threading
# library (pthread on Linux). Nothing here does that.
