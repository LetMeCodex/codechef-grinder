#include <iostream>
#include <vector>
#include <numeric> // Not strictly needed for this solution, but often useful.
#include <cmath>   // Not strictly needed for this solution.
#include <algorithm> // Not strictly needed for this solution.

// Declare P globally to avoid repeated allocations/deallocations for std::vector.
// This is a common optimization for problems with many test cases and small N,
// where the sum of N is constrained.
std::vector<int> P_global;

void solve() {
    int N;
    std::cin >> N;

    // Resize the global vector for the current test case's N.
    // This reuses the allocated memory if N is smaller than or equal to current capacity,
    // or reallocates only if N is larger. Since we use reserve(MAX_N) in main,
    // this call will only change the logical size and not reallocate memory.
    P_global.resize(N); 
    
    int low = 1;
    int high = N;

    // Fill the permutation array from right to left (P_N down to P_1).
    // The loop variable 'i' represents the 1-based index of the element being placed.
    // So P_global[i-1] is the 0-based index in the vector.
    for (int i = N; i >= 1; --i) {
        if (i % 2 != 0) { // If current 1-based index 'i' is odd
            P_global[i - 1] = low;
            low++;
        } else { // If current 1-based index 'i' is even
            P_global[i - 1] = high;
            high--;
        }
    }

    // Output the constructed permutation
    for (int i = 0; i < N; ++i) {
        std::cout << P_global[i] << (i == N - 1 ? "" : " ");
    }
    std::cout << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // Pre-allocate memory for the vector to its maximum possible size.
    // This ensures that no reallocations happen during any test case,
    // significantly reducing memory management overhead.
    P_global.reserve(100005); // Max N is 10^5, so a bit more for safety.

    int T;
    std::cin >> T; // Read the number of test cases.
    while (T--) {
        solve(); // Solve each test case.
    }

    return 0;
}