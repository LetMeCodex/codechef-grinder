#include <bits/stdc++.h> // Includes all standard libraries

// Using the standard namespace as requested
using namespace std;

int main() {
    // Optimize C++ standard streams for competitive programming.
    // Unties cin from cout and disables synchronization with C stdio.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T; // Number of test cases
    cin >> T;
    while (T--) {
        int N; // Size of the N x N chessboard
        cin >> N;

        if (N == 1) {
            cout << 1 << "\n";
        } else if (N == 2) {
            cout << 1 << "\n";
        } else if (N == 3) {
            cout << 2 << "\n";
        } else { // N >= 4
            cout << N << "\n";
        }
    }

    return 0;
}