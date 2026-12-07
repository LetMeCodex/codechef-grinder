#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n;
    cin >> n;
    
    // Using the quadratic formula: k = (sqrt(1 + 8*n) - 1) / 2
    long long ans = (sqrt(1.0 + 8.0 * n) - 1.0) / 2.0;
    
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