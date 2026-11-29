#include <bits/stdc++.h> // Includes all standard libraries, common in competitive programming

// Using the standard namespace to avoid prefixing std:: (e.g., std::cin, std::cout)
using namespace std;

int main() {
    // Optimize C++ standard streams for faster input/output.
    // ios_base::sync_with_stdio(false) unties C++ streams from C standard streams,
    // which can speed up I/O operations.
    // cin.tie(NULL) prevents cin from flushing cout before each input operation,
    // further optimizing I/O.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Declare an integer variable 'N' to store the amount to be paid.
    // The problem constraints state 1 <= N <= 20, so 'int' is sufficient.
    int N;
    // Read the value of N from standard input.
    cin >> N;

    // We need to find the minimum number of coins to pay N rupees.
    // We have one 5-rupee coin and an unlimited supply of 1-rupee coins.
    // The 5-rupee coin can be used at most once.

    // Case 1: If N is less than 5.
    // In this scenario, we cannot use the 5-rupee coin because it would exceed
    // the amount N, and the problem implies exact change.
    // Therefore, we must pay N rupees using only 1-rupee coins.
    // This requires exactly N coins.
    if (N < 5) {
        cout << N << "\n";
    }
    // Case 2: If N is 5 or greater.
    // Here, we have two options to consider for minimizing coins:
    // Option A: Do not use the 5-rupee coin.
    //   We pay N rupees using N 1-rupee coins. Total coins: N.
    // Option B: Use the 5-rupee coin.
    //   We use the one 5-rupee coin (1 coin).
    //   The remaining amount to pay is (N - 5) rupees.
    //   We pay this remaining amount using (N - 5) 1-rupee coins.
    //   Total coins: 1 (for the 5-rupee coin) + (N - 5) (for 1-rupee coins) = N - 4.
    // To find the minimum, we compare the results of Option A (N coins)
    // and Option B (N - 4 coins).
    // Since N - 4 is always less than N (for any N), Option B is always
    // the better choice when N is 5 or greater.
    // So, the minimum number of coins is N - 4.
    else { // N >= 5
        cout << N - 4 << "\n";
    }

    // Return 0 to indicate successful program execution.
    return 0;
}