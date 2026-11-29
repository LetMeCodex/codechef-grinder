#include <iostream> // Required for std::cin, std::cout
#include <vector>   // Required for std::vector
#include <algorithm> // Required for std::sort, std::max

// Function to solve a single test case
void solve() {
    int N;
    std::cin >> N; // Read the number of items

    // Use std::vector to store item costs.
    // Using long long for A_i to be safe, although int would suffice for individual values up to 10^9.
    // The sum of costs definitely requires long long.
    std::vector<long long> A(N); 
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i]; // Read each item's cost
    }

    // The core idea: to minimize the total cost, we should apply larger discounts
    // to items with larger initial costs. This is achieved by sorting the items
    // in non-decreasing order and applying discounts 0, 1, 2, ..., N-1 sequentially.
    // The smallest item gets a discount of 0, the second smallest gets a discount of 1, and so on.
    std::sort(A.begin(), A.end());

    long long total_cost = 0; // Initialize total cost to 0. This must be long long.

    // Iterate through the sorted items and calculate their discounted costs.
    for (int i = 0; i < N; ++i) {
        // The i-th item in the sorted list (0-indexed) receives a discount of 'i'.
        // The cost of an item cannot fall below 0, so we use std::max(0LL, ...).
        // 0LL ensures that 0 is treated as a long long literal for the comparison.
        total_cost += std::max(0LL, A[i] - i);
    }

    std::cout << total_cost << "\n"; // Output the minimum total cost
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // std::cin.tie(NULL) prevents std::cout from flushing before std::cin reads input.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }

    return 0; // Indicate successful execution
}