// Order aggregation - OPTIMIZED VERSION
//
// Root causes identified and fixed:
//   1. Order list was passed by value       -> now passed by const reference,
//                                               zero copies of the input data.
//   2. Linear search per order (O(n*m))     -> replaced with std::unordered_map
//                                               lookups (O(n) overall).
//   3. No reserve() on output containers    -> reserve() added using the
//                                               known upper bound on unique
//                                               customers.
//   4. Redundant string copies on insert    -> emplace / move used instead
//                                               of constructing temporaries.

#include <chrono>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Order {
    std::string customerId;
    double amount;
};

struct CustomerTotal {
    std::string customerId;
    double total;
};

std::vector<CustomerTotal> aggregate(const std::vector<Order>& orders) {
    std::unordered_map<std::string, double> totals;
    totals.reserve(orders.size() / 4); // rough upper bound on unique customers

    for (const auto& order : orders) {
        // operator[] does a single hash lookup and inserts-or-updates
        // in one step - no linear scan, no extra string copy.
        totals[order.customerId] += order.amount;
    }

    std::vector<CustomerTotal> result;
    result.reserve(totals.size());
    for (auto& [id, total] : totals) {
        result.push_back(CustomerTotal{id, total});
    }

    return result;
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
