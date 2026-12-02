#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    // The maximum number of edges we can cut from an N x M grid
    // without splitting the grid into multiple pieces is (N - 1) * (M - 1).
    cout << (n - 1) * (m - 1) << "\n";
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