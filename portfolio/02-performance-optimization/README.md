# C++ Performance Optimization: Order Aggregation (96 ms → ~1 ms)

**Service:** C++ Performance Optimization (algorithm improvements, profiling)

## The problem (as reported by a client)

A reporting pipeline aggregates order totals per customer. It worked fine in testing with a few hundred rows, but once run against a realistic dataset (~60,000 orders / 3,000 customers) it took nearly 100 ms per run — too slow to run on-demand as part of the pipeline.

## Diagnosis

The bottleneck was algorithmic, not a matter of compiler flags:

1. **O(n·m) instead of O(n)** — for every order, the code did a *linear scan* through the results-so-far to find the matching customer, instead of a direct lookup.
2. **Unnecessary copies** — the whole input vector (including every `std::string` customer ID inside it) was passed **by value** into the aggregation function.
3. **No `reserve()`** — the output vector grew one `push_back` at a time with no capacity hint, causing repeated reallocation and copying as it grew.

None of this shows up as a "bug" — the code produced correct results. It just didn't scale, which is exactly the kind of issue that only appears once real data volume hits production.

## The fix

- Replaced the linear scan with `std::unordered_map<std::string, double>` — a single hash lookup per order instead of scanning all results so far.
- Changed the function signature to take the input by `const&` — zero copies of the input data.
- Added `reserve()` on both the map and the output vector using a reasonable upper bound.

## Measured results

Same input data (60,000 orders, 3,000 unique customers), same machine, `-O2`, three runs each:

| Version | Run 1 | Run 2 | Run 3 |
|---|---|---|---|
| Before | 95.92 ms | 96.82 ms | 95.84 ms |
| After | 0.92 ms | 1.12 ms | 0.94 ms |

**~100x faster**, with identical output (`3000` unique customers, correct totals in both versions).

## Files

- `before/aggregate.cpp` — original O(n·m) implementation
- `after/aggregate.cpp` — optimized implementation using `std::unordered_map`

## How to reproduce

```bash
g++ -O2 -std=c++17 -o before_agg before/aggregate.cpp && ./before_agg
g++ -O2 -std=c++17 -o after_agg after/aggregate.cpp && ./after_agg
```
