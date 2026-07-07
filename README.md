[README.md](https://github.com/user-attachments/files/29748117/README.md)
# C++ Bug Fixing & Performance Optimization — Portfolio

I fix C++ bugs, optimize slow code, and solve Visual Studio / CMake build
problems. This repo contains three self-contained, reproducible examples —
each shows a real problem, the root-cause diagnosis, the fix, and
measured/verified results (not just claims).

Hire me on Upwork: *[add your Upwork profile link here]*

## Projects

| # | Project | Service | Result |
|---|---|---|---|
| 1 | [Memory Leak & Crash Fix](01-bug-fix-memory-leak/) | C++ Bug Fixing | Real AddressSanitizer crash & leak → 0 warnings after fix |
| 2 | [Performance Optimization](02-performance-optimization/) | Performance Optimization | 96 ms → ~1 ms (**~100x faster**) on realistic data |
| 3 | [CMake Build Fix](03-cmake-build-fix/) | CMake/Build Troubleshooting | "undefined reference" linker error → clean build |

Each folder contains:
- `before/` — the original buggy / slow / broken code
- `after/` — the fixed version
- `README.md` — problem report → diagnosis → fix → verified result

## How I work

1. Reproduce the issue first (I don't guess — I confirm with tools like AddressSanitizer, profilers, or the actual failing build).
2. Find the root cause, not just a workaround.
3. Fix it with clean, maintainable code.
4. Verify the fix with the same tool that caught the original problem.

## Tech

C++17/20 · CMake · AddressSanitizer/Valgrind · Visual Studio / MSVC · GCC/Clang

## Contact

Available for freelance work on [Upwork](#) — bug fixes, performance
optimization, and build/CMake troubleshooting, typically delivered within
24 hours for most issues.

## License

MIT — see [LICENSE](LICENSE). Feel free to read, learn from, or reference
this code.
