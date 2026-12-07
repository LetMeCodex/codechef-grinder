#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int bitwise_or = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        bitwise_or |= a[i];
    }
    
    // The minimum number of operations is simply the number of set bits 
    // in the bitwise OR of all elements in the array.
    int ans = __builtin_popcount(bitwise_or);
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