#include <bits/stdc++.h>
using namespace std;

// Function to compute combinations: nCr
long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    if (r == 0 || r == n) return 1;
    if (r > n / r) r = n - r;
    long long ans = 1;
    for (int i = 1; i <= r; ++i) {
        ans = ans * (n - i + 1) / i;
    }
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int X, N;
    if (!(cin >> X >> N)) return 0;

    vector<string> cars(N);
    for (int i = 0; i < N; ++i) {
        cin >> cars[i];
    }

    long long total_ways = 0;

    // Each car has 9 compartments
    for (int i = 0; i < N; ++i) {
        string s = cars[i];
        for (int c = 0; c < 9; ++c) {
            // The 6 seats for compartment c (0-indexed)
            // Left side: 4 seats: 4*c to 4*c + 3 (0-indexed)
            // Right side: 2 seats: 54 - 1 - 2*c and 54 - 1 - (2*c + 1)
            int free_count = 0;
            
            // Check 4 seats on the left
            for (int k = 0; k < 4; ++k) {
                int seat_idx = 4 * c + k;
                if (s[seat_idx] == '0') {
                    free_count++;
                }
            }
            
            // Check 2 seats on the right
            int right1 = 54 - 1 - 2 * c;
            int right2 = 54 - 1 - (2 * c + 1);
            if (s[right1] == '0') free_count++;
            if (s[right2] == '0') free_count++;

            // Add the number of ways to choose X free seats from the available free seats in this compartment
            total_ways += nCr(free_count, X);
        }
    }

    cout << total_ways << "\n";

    return 0;
}