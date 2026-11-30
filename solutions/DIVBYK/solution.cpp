#include <iostream> // For standard input/output operations (cin, cout)
#include <vector>   // For std::vector to store array A
#include <numeric>  // For std::gcd (Greatest Common Divisor), available in C++17
#include <set>      // For std::set to store unique reachable GCDs

// Function to solve a single test case
void solve() {
    int N;
    long long K; // K can be up to 10^9, so long long is appropriate for calculations involving it
    std::cin >> N >> K;
    std::vector<long long> A(N); // Array A elements can be up to 10^9
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // Edge case: If K is 1, any product is divisible by 1.
    // An empty subset has product 1, which is divisible by 1.
    if (K == 1) {
        std::cout << "YES\n";
        return;
    }

    // current_gcds stores all unique possible values of gcd(P, K)
    // where P is the product of some subset of elements processed so far.
    // We initialize it with 1, representing the gcd of an empty product (1) with K.
    // gcd(1, K) = 1.
    std::set<long long> current_gcds;
    current_gcds.insert(1);

    // Iterate through each element of the array A
    for (long long val : A) {
        // Optimization: If K is already in current_gcds, it means we have found
        // a subset whose product is divisible by K. Further processing won't change
        // this fact (as any multiple of K is also divisible by K).
        if (current_gcds.count(K)) {
            break; 
        }

        // Create a temporary set for the next iteration's reachable GCDs.
        // Initialize it with all GCDs from the current iteration (representing not including 'val').
        std::set<long long> next_gcds = current_gcds; 

        // For each GCD 'g' reachable in the current iteration,
        // consider including 'val' in the subset.
        for (long long g : current_gcds) {
            // The new GCD will be gcd(g * val, K).
            // g * val can be up to 10^9 * 10^9 = 10^18, which fits in a long long.
            // K is also long long. std::gcd handles long long arguments.
            next_gcds.insert(std::gcd(g * val, K));
        }
        // Update current_gcds for the next iteration.
        current_gcds = next_gcds;
    }

    // After processing all elements, check if K itself is one of the reachable GCDs.
    // If gcd(P, K) == K, it means P is divisible by K.
    if (current_gcds.count(K)) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common practice in competitive programming.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T; // Number of test cases
    std::cin >> T;
    while (T--) {
        solve(); // Solve each test case
    }

    return 0;
}