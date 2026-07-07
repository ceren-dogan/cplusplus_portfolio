// Order aggregation - reported as "too slow with real data" once the
// client's dataset grew past ~50k orders (took several seconds; needed
// to run near-instantly as part of a reporting pipeline).

#include <chrono>
#include <iostream>
#include <string>
#include <vector>

struct Order {
    std::string customerId;
    double amount;
};

struct CustomerTotal {
    std::string customerId;
    double total;
};

// PROBLEM 1: takes the whole order list by value -> copies every
// string in the vector just to call the function.
// PROBLEM 2: linear search (std::find-style loop) through the results
// vector for every single order -> O(n * m) instead of O(n).
// PROBLEM 3: no reserve() on the output vector -> repeated reallocation
// and copying as it grows.
std::vector<CustomerTotal> aggregate(std::vector<Order> orders) {
    std::vector<CustomerTotal> totals;

    for (const auto& order : orders) {
        bool found = false;
        for (auto& ct : totals) {
            if (ct.customerId == order.customerId) {
                ct.total += order.amount;
                found = true;
                break;
            }
        }
        if (!found) {
            // PROBLEM 4: constructing a new CustomerTotal here copies
            // the customerId string again.
            totals.push_back(CustomerTotal{order.customerId, order.amount});
        }
    }

    return totals;
}

std::vector<Order> makeTestData(int numOrders, int numCustomers) {
    std::vector<Order> orders;
    orders.reserve(numOrders);
    for (int i = 0; i < numOrders; ++i) {
        std::string id = "CUST-" + std::to_string(i % numCustomers);
        orders.push_back(Order{id, static_cast<double>((i % 97) + 1)});
    }
    return orders;
}

int main() {
    const int NUM_ORDERS = 60000;
    const int NUM_CUSTOMERS = 3000;

    auto orders = makeTestData(NUM_ORDERS, NUM_CUSTOMERS);

    auto start = std::chrono::high_resolution_clock::now();
    auto totals = aggregate(orders);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << "Orders processed: " << NUM_ORDERS << "\n";
    std::cout << "Unique customers: " << totals.size() << "\n";
    std::cout << "Time: " << elapsed.count() << " ms\n";

    return 0;
}
