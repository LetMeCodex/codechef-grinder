#include <iostream>
#include <vector>
#include <numeric> 
#include <algorithm> 
#include <limits> 

// Function to solve a single test case
void solve() {
    int N;
    std::cin >> N;
    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // P[i] stores the prefix sum up to A[i-1] (1-indexed P, 0-indexed A)
    // P[0] = 0
    // P[i] = A[0] + ... + A[i-1]
    std::vector<long long> P(N + 1);
    P[0] = 0;
    for (int i = 0; i < N; ++i) {
        P[i+1] = P[i] + A[i];
    }

    // Check if the original array is already good
    bool original_good = true;
    for (int i = 1; i <= N; ++i) {
        if (P[i] < 0) {
            original_good = false;
            break;
        }
    }
    if (original_good) {
        std::cout << "YES\n";
        return;
    }

    // Precompute prefix minimums of P
    // prefix_min_P_actual[i] = min(P[1], ..., P[i])
    // This vector is 1-indexed from 1 to N.
    std::vector<long long> prefix_min_P_actual(N + 1);
    // N >= 2 according to constraints, so P[1] always exists.
    prefix_min_P_actual[1] = P[1];
    for (int i = 2; i <= N; ++i) {
        prefix_min_P_actual[i] = std::min(prefix_min_P_actual[i-1], P[i]);
    }
    
    // Precompute suffix minimums of P
    // suffix_min_P[i] = min(P[i], ..., P[N])
    // This vector is 1-indexed from 1 to N, with an extra element at N+1 for sentinel.
    std::vector<long long> suffix_min_P(N + 2);
    // Use a very large value as sentinel for an empty suffix minimum.
    suffix_min_P[N+1] = std::numeric_limits<long long>::max(); 
    for (int i = N; i >= 1; --i) {
        suffix_min_P[i] = std::min(P[i], suffix_min_P[i+1]);
    }

    bool possible = false;
    // Iterate through each element A_k (1-indexed k) to consider deleting it
    for (int k = 1; k <= N; ++k) { 
        // Condition 1: All prefix sums before the deleted element A_k must be non-negative.
        // These are P[1], ..., P[k-1].
        long long min_prefix_before_k;
        if (k == 1) {
            // If A_1 is deleted, there are no elements before it. Condition is vacuously true.
            min_prefix_before_k = 0; 
        } else {
            min_prefix_before_k = prefix_min_P_actual[k-1];
        }

        // Condition 2: All prefix sums after the deleted element A_k must be non-negative.
        // Let A' be the array after deleting A_k.
        // For j from k to N-1, the new prefix sum P'[j] = P[k-1] + (P[j+1] - P[k]).
        // We need P'[j] >= 0 for all such j.
        // This is equivalent to P[k-1] - P[k] + P[j+1] >= 0 for all j from k to N-1.
        // Which means P[k-1] - P[k] + min(P[k+1], ..., P[N]) >= 0.
        long long min_val_after_deletion_adjusted;
        if (k == N) {
            // If A_N is deleted, the new array is A_1, ..., A_{N-1}.
            // Its prefix sums are P[1], ..., P[N-1].
            // The condition for these is already covered by min_prefix_before_k (which is prefix_min_P_actual[N-1]).
            // So, the "after deletion" part is vacuously true.
            min_val_after_deletion_adjusted = 0; 
        } else {
            min_val_after_deletion_adjusted = P[k-1] - P[k] + suffix_min_P[k+1];
        }
        
        if (min_prefix_before_k >= 0 && min_val_after_deletion_adjusted >= 0) {
            possible = true;
            break; // Found a valid deletion, no need to check further
        }
    }

    if (possible) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    // Fast I/O
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}