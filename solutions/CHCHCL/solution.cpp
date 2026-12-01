#include <iostream> // Required for standard input/output operations (cin, cout)

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This unties cin/cout from C's stdio and prevents flushing cout before cin.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T; // Declare an integer variable T for the number of test cases.
    std::cin >> T; // Read the number of test cases.

    // Loop T times, once for each test case.
    while (T--) {
        long long n, m; // Declare long long variables for n and m to handle large inputs (up to 10^9).
        std::cin >> n >> m; // Read the dimensions of the chocolate bar.

        // The game is a finite impartial game where the total number of moves is fixed.
        // Each cut increases the number of pieces by one.
        // To go from 1 initial piece to n*m individual 1x1 pieces,
        // exactly (n*m - 1) cuts must be made.
        //
        // If the total number of moves (n*m - 1) is odd, the first player wins.
        // If the total number of moves (n*m - 1) is even, the second player wins.
        //
        // (n*m - 1) is odd  <=> n*m is even.
        // (n*m - 1) is even <=> n*m is odd.
        //
        // n*m is even if at least one of n or m is even.
        // n*m is odd if and only if both n and m are odd.
        //
        // So, the first player wins if (n is even OR m is even).
        // Otherwise (if both n and m are odd), the second player wins.

        if (n % 2 == 0 || m % 2 == 0) {
            // If n or m is even, then n*m is even.
            // This means (n*m - 1) is odd, so the first player wins.
            std::cout << "Yes\n";
        } else {
            // If both n and m are odd, then n*m is odd.
            // This means (n*m - 1) is even, so the second player wins.
            std::cout << "No\n";
        }
    }

    return 0; // Indicate successful program execution.
}