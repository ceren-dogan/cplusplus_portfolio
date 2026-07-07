# C++ Portfolio — Bug Fixing, Performance Optimization, Build Troubleshooting

Three self-contained examples matching my Upwork services, each with a
reported problem, root-cause diagnosis, the fix, and measured/verified results.

| # | Project | Service | Highlight |
|---|---|---|---|
| 1 | [Memory Leak & Crash Fix](01-bug-fix-memory-leak/) | C++ Bug Fixing | Real AddressSanitizer crash → 0 warnings after fix |
| 2 | [Performance Optimization](02-performance-optimization/) | Performance Optimization | 96 ms → ~1 ms (~100x) on real data |
| 3 | [CMake Build Fix](03-cmake-build-fix/) | CMake/Build Troubleshooting | "undefined reference" linker error → clean build |

Each folder contains the original (broken/slow) code and the fixed
version, with a `README.md` walking through the diagnosis.
