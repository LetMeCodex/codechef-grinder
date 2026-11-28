#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <queue>

// DSU parent array. It's global to avoid reallocating for each test case,
// but must be re-initialized per test case.
std::vector<int> next_unmarked;

// Find function for DSU: returns the smallest index j >= i that is not yet marked K.
// N is passed to handle the sentinel value correctly.
int find_unmarked(int i, int N) {
    if (i >= N) { // Base case: if we go past N-1, return N (sentinel)
        return N;
    }
    if (next_unmarked[i] == i) { // If i is its own parent, it's the smallest unmarked index >= i
        return i;
    }
    // Path compression: make i point directly to the representative
    return next_unmarked[i] = find_unmarked(next_unmarked[i], N);
}

void solve() {
    int N;
    long long K;
    std::cin >> N >> K;
    std::vector<long long> A(N);
    
    std::vector<bool> is_K_reachable(N, false);
    std::queue<int> Q;

    // Initialize DSU parent array for the current test case.
    // next_unmarked[i] = i means i is currently unmarked.
    // next_unmarked[N] is a sentinel, indicating no more indices.
    next_unmarked.assign(N + 1, 0); // Resize and initialize with 0s
    std::iota(next_unmarked.begin(), next_unmarked.end(), 0); // Set next_unmarked[i] = i

    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
        if (A[i] == K) {
            if (!is_K_reachable[i]) { // Only process if not already marked
                is_K_reachable[i] = true;
                Q.push(i);
                // Mark 'i' as processed in DSU. Its 'next_unmarked' should point to the next unmarked index after 'i'.
                // This effectively "unions" 'i' with 'i+1' in terms of reachability.
                next_unmarked[i] = find_unmarked(i + 1, N);
            }
        }
    }

    // The global middle index we need to make K to make the entire array K.
    int m_full_0based = (N - 1) / 2;

    while (!Q.empty()) {
        int p = Q.front();
        Q.pop();

        // Calculate the maximum range [L_p, R_p] that A[p] can make K in one step
        // by being the middle element.
        // Condition: 2*p <= L_0 + R_0 <= 2*p + 1 (for 0-indexed L_0, R_0)
        int L_p = std::max(0, 2 * p - (N - 1));
        int R_p = std::min(N - 1, 2 * p + 1);

        // Iterate through the range [L_p, R_p] and mark newly reachable indices.
        // Use DSU to jump over already marked indices efficiently.
        int curr = find_unmarked(L_p, N);
        while (curr <= R_p) {
            // 'curr' is a newly reachable index
            is_K_reachable[curr] = true;
            Q.push(curr);
            
            // Mark 'curr' as processed in DSU. Its 'next_unmarked' should point to the next unmarked index after 'curr'.
            next_unmarked[curr] = find_unmarked(curr + 1, N);
            
            // Move to the next unmarked index in the range
            curr = find_unmarked(curr, N);
        }
    }

    if (is_K_reachable[m_full_0based]) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }
    return 0;
}