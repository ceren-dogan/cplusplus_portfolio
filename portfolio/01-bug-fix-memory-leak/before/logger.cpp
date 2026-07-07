// LogBuffer - a simple in-memory log buffer used before flushing to disk.
// Reported symptoms: random crashes after ~1000 log entries, and memory
// usage that keeps climbing during long-running sessions.

#include <cstring>
#include <iostream>

class LogBuffer {
public:
    LogBuffer(size_t capacity) {
        m_capacity = capacity;
        m_data = new char[capacity];
        m_size = 0;
    }

    ~LogBuffer() {
        // BUG 1: destructor never frees m_data -> memory leak on every
        // LogBuffer that goes out of scope.
    }

    // BUG 2: no copy constructor / copy assignment defined.
    // Default (shallow) copy means two LogBuffer objects end up pointing
    // at the same m_data. When both destructors run, this causes a
    // double free / undefined behavior (the crash the client is seeing).

    void append(const char* message) {
        size_t len = strlen(message);

        // BUG 3: off-by-one - no bounds check against m_capacity at all.
        // Any message that doesn't fit simply overflows the buffer.
        memcpy(m_data + m_size, message, len);
        m_size += len;
    }

    LogBuffer* getSnapshot() {
        // BUG 4: returns a raw pointer to a locally-created object that
        // the caller is expected to delete, but nothing in the public
        // API documents ownership. Callers routinely forget to delete
        // it, and some delete it twice.
        LogBuffer* snap = new LogBuffer(m_capacity);
        snap->m_size = m_size;
        memcpy(snap->m_data, m_data, m_size);
        return snap;
    }

    void print() const {
        std::cout.write(m_data, m_size);
        std::cout << std::endl;
    }

private:
    char* m_data;
    size_t m_size;
    size_t m_capacity;
};

int main() {
    LogBuffer logs(64);
    logs.append("Service started");
    logs.append(" | user=42 action=login");

    // Passed by value -> shallow copy -> double free at program exit.
    LogBuffer copy = logs;
    copy.print();

    // Simulates a long-running session generating many entries;
    // in the real report this is where the client saw memory grow
    // unbounded (LogBuffer::getSnapshot leaking every call).
    for (int i = 0; i < 5; ++i) {
        LogBuffer* snap = logs.getSnapshot();
        snap->print();
        // snap is never deleted here in the original code path that
        // triggered the client's ticket.
    }

    return 0;
}
