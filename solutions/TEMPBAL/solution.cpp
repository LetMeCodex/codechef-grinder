#include <bits/stdc++.h> // Includes all standard libraries

// Use the standard namespace to avoid prefixing std::
using namespace std;

// Function to solve a single test case
void solve() {
    int n;
    cin >> n; // Read N, the number of chambers

    long long current_prefix_sum = 0; // Stores S_k, the sum of A_1 to A_k
                                      // Needs long long as A_i can be up to 10^6 and N up to 5*10^5,
                                      // so S_k can be up to 5*10^11.
    long long total_seconds = 0;      // Stores the sum of |S_k| for k=1 to N-1
                                      // Needs long long as it can be up to N * (N * max(|A_i|))
                                      // which is approx 5*10^5 * 5*10^11 = 2.5*10^17.

    // Iterate through the chambers to calculate prefix sums
    for (int i = 0; i < n; ++i) {
        long long a_val; // Temperature of the current chamber A_{i+1} (1-indexed) or A_i (0-indexed)
        cin >> a_val;
        
        // Update the current prefix sum
        // If A is 0-indexed: current_prefix_sum after this line is sum(A_0...A_i)
        // If A is 1-indexed: current_prefix_sum after this line is sum(A_1...A_{i+1})
        // For consistency with problem statement (S_k = sum A_1...A_k), let's use 1-indexed thinking for S_k.
        // So, after reading A_i (which is A_{i+1} in 1-indexed terms), current_prefix_sum becomes S_{i+1}.
        current_prefix_sum += a_val;

        // We need to sum |S_k| for k from 1 to N-1.
        // S_0 is always 0. S_N is always 0 (given constraint that sum of A_i is 0).
        // The loop variable `i` goes from 0 to N-1.
        // When `i` is 0, `current_prefix_sum` is S_1.
        // When `i` is N-2, `current_prefix_sum` is S_{N-1}.
        // When `i` is N-1, `current_prefix_sum` is S_N. We should NOT add S_N to total_seconds.
        // So, we add `abs(current_prefix_sum)` only if `i` is less than `n-1`.
        if (i < n - 1) {
            total_seconds += abs(current_prefix_sum);
        }
    }
    
    // Print the minimum number of seconds for this test case
    cout << total_seconds << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is crucial for competitive programming problems with large I/O.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases
    while (t--) {
        solve(); // Solve each test case
    }

    return 0;
}