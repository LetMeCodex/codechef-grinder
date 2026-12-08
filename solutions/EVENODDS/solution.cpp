#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int total_odd = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] % 2 != 0) {
            total_odd++;
        }
    }

    // If the total number of odd integers is even, the whole array is balanced.
    if (total_odd % 2 == 0) {
        cout << n << "\n";
        return;
    }

    // If the total number of odd integers is odd, we can remove either
    // all elements up to the first odd number (inclusive) OR
    // all elements from the last odd number to the end (inclusive).
    // The maximum length will be max(N - first_odd_index - 1, last_odd_index).
    int first_odd = -1, last_odd = -1;
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 != 0) {
            if (first_odd == -1) {
                first_odd = i;
            }
            last_odd = i;
        }
    }

    int ans = max(n - 1 - first_odd, last_odd);
    cout << ans << "\n";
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