#include <iostream> // Required for std::cin, std::cout
#include <vector>   // Required for std::vector
#include <algorithm> // Required for std::max, std::abs

// Function to solve a single test case
void solve() {
    int N;
    long long K; // K can be up to 2e6, but its values are used in differences.
                 // Storing K as long long is safe, though int would also work for K itself.
    std::cin >> N >> K;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // If N=1, there are no adjacent differences, so the sum is always 0.
    // No operation can change this.
    if (N == 1) {
        std::cout << 0 << "\n";
        return;
    }

    // Calculate the initial sum of adjacent differences
    long long initial_sum = 0;
    for (int i = 0; i < N - 1; ++i) {
        initial_sum += std::abs(A[i] - A[i+1]);
    }

    // Initialize max_total_sum with the initial sum (case where no operation is performed)
    long long max_total_sum = initial_sum;

    // Iterate through each element A[i] to consider changing it
    for (int i = 0; i < N; ++i) {
        // Calculate the contribution of A[i] to the sum *before* changing it.
        // This depends on whether A[i] has left/right neighbors.
        long long old_contribution = 0;
        if (i > 0) { // A[i] has a left neighbor A[i-1]
            old_contribution += std::abs(A[i-1] - A[i]);
        }
        if (i < N - 1) { // A[i] has a right neighbor A[i+1]
            old_contribution += std::abs(A[i] - A[i+1]);
        }

        // According to the analysis, the optimal value 'x' to replace A[i] with
        // will always be either 1 or K to maximize the sum of differences involving A[i].

        // Try replacing A[i] with x = 1
        long long new_contribution_x1 = 0;
        if (i > 0) {
            new_contribution_x1 += std::abs(A[i-1] - 1);
        }
        if (i < N - 1) {
            new_contribution_x1 += std::abs(1 - A[i+1]);
        }
        // Update max_total_sum: initial_sum - old_contribution (remove old terms) + new_contribution_x1 (add new terms)
        max_total_sum = std::max(max_total_sum, initial_sum - old_contribution + new_contribution_x1);

        // Try replacing A[i] with x = K
        long long new_contribution_xK = 0;
        if (i > 0) {
            new_contribution_xK += std::abs(A[i-1] - K);
        }
        if (i < N - 1) {
            new_contribution_xK += std::abs(K - A[i+1]);
        }
        // Update max_total_sum similarly
        max_total_sum = std::max(max_total_sum, initial_sum - old_contribution + new_contribution_xK);
    }

    std::cout << max_total_sum << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Number of test cases
    std::cin >> t;
    while (t--) {
        solve(); // Solve each test case
    }

    return 0;
}