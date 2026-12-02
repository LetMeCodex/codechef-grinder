#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // A single element cannot sum to 0 using non-zero values.
    if (n == 1) {
        cout << -1 << "\n";
        return;
    }
    
    // If N is even, we can pair 1 and -1 (or any x and -x) N/2 times.
    // For example: 1, -1, 1, -1, ...
    if (n % 2 == 0) {
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                cout << 1 << " ";
            } else {
                cout << -1 << " ";
            }
        }
        cout << "\n";
    } 
    // If N is odd (and N >= 3), we can use: 3, -2, -1, followed by pairs of (1, -1).
    // Sum = 3 - 2 - 1 + 0 = 0.
    else {
        cout << 3 << " " << -2 << " " << -1 << " ";
        for (int i = 0; i < n - 3; ++i) {
            if (i % 2 == 0) {
                cout << 1 << " ";
            } else {
                cout << -1 << " ";
            }
        }
        cout << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}