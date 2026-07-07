// LogBuffer - FIXED VERSION
//
// Root causes identified and fixed:
//   1. Missing delete[] in destructor            -> memory leak
//   2. No copy constructor / assignment (Rule of 3/5 violation)
//                                                  -> double free / UB on copy
//   3. append() had no bounds checking             -> heap buffer overflow
//   4. getSnapshot() returned an owning raw pointer with unclear
//      ownership                                  -> leaked or double-freed
//      by callers
//
// Fix strategy: apply RAII with std::vector<char> for storage (no manual
// new/delete at all), grow the buffer safely instead of overflowing it,
// and return snapshots by value (std::unique_ptr alternative also shown
// in comments) so ownership is unambiguous.

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class LogBuffer {
public:
    explicit LogBuffer(size_t capacity) {
        m_data.reserve(capacity);
    }

    // FIX 1 & 2: std::vector manages its own memory, so the compiler-
    // generated copy constructor, copy assignment, move constructor,
    // move assignment, and destructor are all correct and safe by
    // default. No manual memory management left to get wrong.

    void append(const std::string& message) {
        // FIX 3: grow instead of overflowing. If a hard cap is required
        // by spec, truncate explicitly here instead of writing past
        // the end of the buffer.
        m_data.insert(m_data.end(), message.begin(), message.end());
    }

    // FIX 4: return by value. The caller gets an independent copy with
    // clear, single ownership - nothing to delete, nothing to leak.
    LogBuffer getSnapshot() const {
        LogBuffer snap(m_data.capacity());
        snap.m_data = m_data;
        return snap;
    }

    void print() const {
        std::cout.write(m_data.data(), static_cast<std::streamsize>(m_data.size()));
        std::cout << std::endl;
    }

private:
    std::vector<char> m_data;
};

int main() {
    LogBuffer logs(64);
    logs.append("Service started");
    logs.append(" | user=42 action=login");

    LogBuffer copy = logs;   // safe deep copy, no shared ownership
    copy.print();

    // The originally-overflowing structured log line now grows the
    // buffer safely instead of corrupting the heap.
    logs.append(" | 2026-07-05T10:22:01Z user=4821 action=checkout_completed order_id=99231 amount=249.90");
    logs.print();

    for (int i = 0; i < 5; ++i) {
        LogBuffer snap = logs.getSnapshot();
        snap.print();
        // No delete needed - snap is destroyed automatically, no leak.
    }

    return 0;
}
