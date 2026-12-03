#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n;
    cin >> n;
    
    // Minimum entertainment sum is always n - 2
    // Maximum entertainment sum is (n - 1) * (n - 2) / 2
    long long min_sum = n - 2;
    long long max_sum = (n - 1) * (n - 2) / 2;
    
    cout << min_sum << " " << max_sum << "\n";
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