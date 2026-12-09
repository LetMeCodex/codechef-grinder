#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // It is a known property that for odd N, no such permutation exists.
    if (n % 2 != 0) {
        cout << -1 << "\n";
        return;
    }
    
    // For even N, we can construct the permutation by swapping adjacent elements
    // in pairs: (2, 1), (4, 3), (6, 5), ..., (N, N-1).
    // This ensures prefix sums at even lengths are odd and prefix sums at odd lengths
    // don't divide by the length in a problematic way.
    vector<int> p(n);
    for (int i = 0; i < n; i += 2) {
        p[i] = i + 2;
        p[i + 1] = i + 1;
    }
    
    for (int i = 0; i < n; ++i) {
        cout << p[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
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