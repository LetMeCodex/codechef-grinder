#include <bits/stdc++.h> // Includes iostream and other standard libraries

// Using the standard namespace as requested
using namespace std;

int main() {
    // Enable fast I/O operations as requested.
    // This unties cin from cout and disables synchronization with C's stdio.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Declare variables to store the input scores.
    // X: Australia's score in the 1st innings.
    // Y: India's score in the 2nd innings.
    // Z: Australia's score in the 3rd innings.
    int X, Y, Z;

    // Read the three space-separated integers from standard input.
    cin >> X >> Y >> Z;

    // Calculate Australia's combined total score from their two innings.
    // Australia bats in the 1st (X runs) and 3rd (Z runs) innings.
    int australia_total_score = X + Z;

    // India's current total score after their first innings (2nd innings of the match).
    // India has batted once (Y runs) and is yet to bat in the 4th innings.
    int india_current_score = Y;

    // Variable to store the minimum number of runs India must score in the 4th innings to win.
    int runs_needed_in_4th_innings;

    // According to the problem statement, India wins by strictly exceeding the opponent's total.
    // There's a special condition: if India's current score already exceeds Australia's combined total,
    // India has already won before the 4th innings.
    if (india_current_score > australia_total_score) {
        // If India has already won, they need 0 more runs in the 4th innings.
        runs_needed_in_4th_innings = 0;
    } else {
        // If India has not yet won (i.e., india_current_score <= australia_total_score),
        // they need to score enough runs to first match Australia's total,
        // and then one additional run to strictly exceed it.
        //
        // Runs required to reach Australia's total = australia_total_score - india_current_score.
        // To strictly exceed, India needs 1 more run than that.
        // So, total runs needed = (australia_total_score - india_current_score) + 1.
        runs_needed_in_4th_innings = (australia_total_score - india_current_score) + 1;
    }

    // Print the calculated minimum number of runs India must score,
    // followed by a newline character as required for output format.
    cout << runs_needed_in_4th_innings << "\n";

    // Return 0 to indicate successful program execution.
    return 0;
}