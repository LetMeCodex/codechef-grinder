#include <iostream>

void solve() {
    long long N, M, K, X;
    std::cin >> N >> M >> K >> X;

    // Calculate total days in one cycle of K years.
    // A cycle consists of (K-1) normal years and 1 MOB year.
    // Days in (K-1) normal years = (K-1) * N
    // Days in 1 MOB year = N + M
    // Total days in one cycle = (K-1) * N + (N + M) = K*N + M
    long long days_in_cycle = K * N + M;

    // Calculate the 1-indexed day number within the current K-year block.
    // (X - 1) represents the number of days passed before the X-th day.
    // (X - 1) / days_in_cycle gives the number of full K-year blocks passed.
    // (X - 1) % days_in_cycle gives the 0-indexed day within the current block.
    // Adding 1 makes it 1-indexed.
    long long days_into_current_block = (X - 1) % days_in_cycle + 1;

    // Calculate total days in the first (K-1) normal years of a block.
    // These are the years that are NOT MOB years within a K-year cycle,
    // assuming K > 1. If K=1, this value is 0.
    long long days_in_K_minus_1_normal_years = (K - 1) * N;

    // Determine if the day falls into a normal year or a MOB year within its block.
    if (days_into_current_block <= days_in_K_minus_1_normal_years) {
        // The day falls into one of the first (K-1) years of the current block.
        // These years are not MOB years.
        std::cout << "NO\n";
    } else {
        // The day falls into the K-th year of the current block.
        // The K-th year of any block is always a MOB year.
        // This is because its absolute year number will be a multiple of K.
        // (e.g., (num_full_cycles_passed * K) + K = (num_full_cycles_passed + 1) * K)
        std::cout << "YES\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases.
    while (T--) {
        solve(); // Solve each test case.
    }
    return 0;
}