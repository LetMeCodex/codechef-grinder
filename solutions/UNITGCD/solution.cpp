#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    if (n == 1) {
        cout << 1 << "\n";
        cout << "1 1\n";
        return;
    }
    if (n == 2) {
        cout << 1 << "\n";
        cout << "2 1 2\n";
        return;
    }
    if (n == 3) {
        cout << 1 << "\n";
        cout << "3 1 2 3\n";
        return;
    }

    // For n >= 4
    cout << n / 2 << "\n";

    if (n % 2 != 0) {
        cout << "3 1 2 " << n << "\n";
        for (int i = 3; i < n; i += 2) {
            cout << "2 " << i << " " << i + 1 << "\n";
        }
    } else {
        cout << "2 1 2\n";
        for (int i = 3; i < n; i += 2) {
            cout << "2 " << i << " " << i + 1 << "\n";
        }
    }
}

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}