# C++ Bug Fix: Memory Leak, Buffer Overflow & Unsafe Copy in a Log Buffer

**Service:** C++ Bug Fixing (memory issues, crashes)

## The problem (as reported by a client)

A `LogBuffer` class used to buffer log lines before flushing them to disk was:
- Crashing intermittently in production
- Slowly consuming more and more memory during long-running sessions

## Diagnosis

Building the code with AddressSanitizer (`-fsanitize=address`) immediately surfaced three separate root causes hiding behind one vague symptom ("it crashes sometimes"):

1. **Heap buffer overflow** — `append()` copied into the internal buffer with no bounds check. A longer-than-expected log line (the kind that inevitably shows up in production, not in tests) wrote past the end of the allocation and corrupted the heap.
2. **Memory leak** — the destructor never freed the buffer, and `getSnapshot()` returned an owning raw pointer with no clear contract, so callers routinely never freed it.
3. **Rule-of-3/5 violation** — no copy constructor was defined, so copying a `LogBuffer` did a shallow pointer copy. Depending on destruction order this leads to double frees or use-after-free — undefined behavior that manifests as "random" crashes.

Real AddressSanitizer output from the original code:

```
==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x506000000060
WRITE of size 93 at 0x506000000060 thread T0
    #0 in memcpy
    #1 in LogBuffer::append(char const*) logger.cpp:14
    #2 in main crash_demo.cpp:28

0x506000000060 is located 0 bytes after 64-byte region [0x...020,0x...060)
```

```
SUMMARY: AddressSanitizer: 504 byte(s) leaked in 11 allocation(s).
```

## The fix

Rewrote the class around `std::vector<char>` (RAII) instead of manual `new[]`/raw pointers:
- No manual memory management left to get wrong — the compiler-generated copy/move/destructor are all correct by default.
- `append()` grows the buffer safely instead of writing past its end.
- `getSnapshot()` returns by value, so ownership is unambiguous and there's nothing for the caller to leak or double-free.

Result: same public behavior, same performance characteristics, zero ASan warnings.

```
$ g++ -fsanitize=address -o logger_asan logger.cpp && ./logger_asan
Service started | user=42 action=login
Service started | user=42 action=login | 2026-07-05T10:22:01Z user=4821 action=checkout_completed order_id=99231 amount=249.90
...
(exit code 0 — no leaks, no crash)
```

## Files

- `before/logger.cpp` — original code with the three bugs (kept for reference, do not use)
- `before/crash_demo.cpp` — minimal repro isolating the buffer overflow
- `after/logger.cpp` — fixed implementation

## How to reproduce

```bash
# Original (crashes / leaks):
g++ -g -fsanitize=address -o crash_demo before/crash_demo.cpp && ./crash_demo
g++ -g -fsanitize=address -o logger_leak before/logger.cpp && ./logger_leak

# Fixed (clean):
g++ -g -fsanitize=address -o logger_fixed after/logger.cpp && ./logger_fixed
```
