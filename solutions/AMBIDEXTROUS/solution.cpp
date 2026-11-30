#include <bits/stdc++.h> // Includes all standard libraries, as per problem instructions

// Using namespace std; is common in competitive programming and allowed by instructions
using namespace std; 

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common practice in competitive programming to avoid TLE (Time Limit Exceeded).
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T; // Read the number of test cases

    while (T--) { // Loop T times, decrementing T in each iteration
        int L, R, M;
        cin >> L >> R >> M; // Read Chef's writing speed (L), coding speed (R), and total minutes (M)

        // Calculate the number of pages Chef has started.
        // The problem states that "started" pages count.
        // This is equivalent to ceil(M / L).
        // In integer arithmetic, ceil(A / B) can be computed as (A + B - 1) / B.
        int pages_started = (M + L - 1) / L;

        // Calculate the number of lines of code Chef has finished.
        // The problem states that "finished" lines count.
        // This is equivalent to floor(M / R).
        // In integer arithmetic, floor(A / B) is simply A / B.
        int lines_finished = M / R;

        // Chef's total satisfaction is the sum of pages started and lines finished.
        int total_satisfaction = pages_started + lines_finished;

        // Output the result for the current test case, followed by a newline.
        cout << total_satisfaction << "\n";
    }

    return 0; // Indicate successful execution
}