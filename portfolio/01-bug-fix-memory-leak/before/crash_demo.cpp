#include <cstring>
#include <iostream>

class LogBuffer {
public:
    LogBuffer(size_t capacity) {
        m_capacity = capacity;
        m_data = new char[capacity];
        m_size = 0;
    }
    ~LogBuffer() {}
    void append(const char* message) {
        size_t len = strlen(message);
        memcpy(m_data + m_size, message, len); // no bounds check
        m_size += len;
    }
    void print() const { std::cout.write(m_data, m_size); std::cout << std::endl; }
private:
    char* m_data;
    size_t m_size;
    size_t m_capacity;
};

int main() {
    // Client's real-world case: a 64-byte buffer receiving a longer
    // structured log line (timestamp + user id + action + metadata).
    LogBuffer logs(64);
    logs.append("2026-07-05T10:22:01Z | user=4821 | action=checkout_completed | order_id=99231 | amount=249.90");
    logs.print();
    return 0;
}
