#include <iostream>
#include <thread>
#include "mathutils/mathutils.h"

int main() {
    long long result = 0;

    // Simulates a small worker thread, matching the client's real app
    // which processes chunks of data concurrently.
    std::thread worker([&result]() {
        result = mathutils::sumRange(1, 1000000);
    });
    worker.join();

    std::cout << "Sum: " << result << std::endl;
    return 0;
}
