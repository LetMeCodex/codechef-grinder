#include <iostream> // Required for standard input/output operations
#include <vector>   // Not strictly necessary for this solution, but often useful
#include <numeric>  // Not used
#include <algorithm> // Not used

// As requested, include <bits/stdc++.h>
#include <bits/stdc++.h>

// Function to solve a single test case
void solve() {
    int N;
    std::cin >> N; // Read the size of the array N

    // Construct the array A with N distinct odd numbers: 1, 3, 5, ..., (2N-1)
    // The sum of any two odd numbers is always an even number.
    // Since all elements in the array A are odd, no sum of two elements
    // can ever be equal to an element in A (as an odd number cannot be even).
    // This satisfies the condition A_i + A_j != A_k.
    for (int i = 1; i <= N; ++i) {
        // The i-th odd number (1-indexed) is 2*i - 1.
        std::cout << (2 * i - 1);
        // Print a space after each number, except for the last one
        if (i < N) {
            std::cout << " ";
        }
    }
    std::cout << "\n"; // Newline after each test case's output
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common competitive programming optimization.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }

    return 0; // Indicate successful execution
}