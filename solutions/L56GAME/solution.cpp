#include <bits/stdc++.h> // Includes all standard libraries

using namespace std; // Use the standard namespace

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This unties cin/cout from C's stdio and prevents flushing cout before cin.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T; // Read the number of test cases

    while (T--) { // Loop through each test case
        int N;
        cin >> N; // Read the number of elements in the sequence

        int odd_count = 0;
        int even_count = 0;

        // Iterate through the sequence elements to count odd and even numbers
        for (int i = 0; i < N; ++i) {
            int A_i;
            cin >> A_i; // Read each element
            if (A_i % 2 == 0) {
                even_count++;
            } else {
                odd_count++;
            }
        }

        // Apply the derived logic:
        // If the count of odd numbers is even, all odd numbers can be paired up
        // and converted into even numbers. Then, all resulting even numbers
        // (original evens + new evens from odd pairs) can be combined into a single even number.
        // So, the final size will be 1.
        if (odd_count % 2 == 0) {
            cout << 1 << "\n";
        } else {
            // If the count of odd numbers is odd, one odd number will always remain.
            // The other (odd_count - 1) odd numbers can be paired up and combined
            // into (odd_count - 1) / 2 even numbers.
            //
            // We need to check if there are any even numbers remaining or generated
            // that can form a pair with the single remaining odd number.
            //
            // Case: If odd_count is 1 AND even_count is 0, it means the sequence
            // initially contained only one odd number (e.g., [5]). No operations
            // are possible, and the final size is 1.
            if (odd_count == 1 && even_count == 0) {
                cout << 1 << "\n";
            } else {
                // Otherwise (odd_count is odd, but either odd_count > 1 or even_count > 0):
                // We will have one odd number remaining, and at least one even number
                // (either from original even_count or generated from odd pairs).
                // All even numbers can be combined into a single even number.
                // This leaves us with one odd number and one even number.
                // Their sum is odd, so they cannot be combined.
                // The final size will be 2.
                cout << 2 << "\n";
            }
        }
    }

    return 0; // Indicate successful execution
}