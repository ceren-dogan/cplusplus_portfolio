add_library(mathutils mathutils.cpp)

# FIX: expose this directory's parent so consumers can #include
# "mathutils/mathutils.h" regardless of where they live in the tree.
target_include_directories(mathutils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
