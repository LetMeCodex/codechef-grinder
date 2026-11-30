#include <bits/stdc++.h> // Includes iostream, vector, etc.

using namespace std; // As requested by the problem statement

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int odd_count = 0;
    int ans = 0; // int is sufficient for ans, max N is 5e5

    // Initialize the first window (elements from index 0 to k-1)
    for (int i = 0; i < k; ++i) {
        if (a[i] % 2 != 0) { // Check if odd (A_i % 2 != 0)
            odd_count++;
        }
    }

    // If the first window contains at least one odd number, count it
    if (odd_count > 0) {
        ans++;
    }

    // Slide the window
    // The window moves from [0, k-1] to [1, k], then [2, k+1], ..., up to [n-k, n-1]
    // The loop variable 'i' represents the rightmost element of the current window.
    // So, 'i' goes from k to n-1.
    // When 'i' is k, the window is [1, k]. Element a[0] leaves, a[k] enters.
    // When 'i' is n-1, the window is [n-k, n-1]. Element a[n-k-1] leaves, a[n-1] enters.
    for (int i = k; i < n; ++i) {
        // Element leaving the window is a[i-k]
        if (a[i - k] % 2 != 0) {
            odd_count--;
        }
        // Element entering the window is a[i]
        if (a[i] % 2 != 0) {
            odd_count++;
        }

        // Check the current window (which now ends at index i)
        if (odd_count > 0) {
            ans++;
        }
    }

    cout << ans << "\n";
}

int main() {
    // Fast I/O setup
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases
    while (t--) { // Loop through each test case
        solve();
    }

    return 0;
}