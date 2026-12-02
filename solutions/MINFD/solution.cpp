#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long x;
    cin >> n >> x;
    
    vector<long long> a(n);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        total += a[i];
    }
    
    if (total < x) {
        cout << -1 << "\n";
        return;
    }
    
    // Sort in descending order to pick the largest FDs first
    sort(a.rbegin(), a.rend());
    
    long long current_sum = 0;
    int count = 0;
    for (int i = 0; i < n; i++) {
        current_sum += a[i];
        count++;
        if (current_sum >= x) {
            cout << count << "\n";
            return;
        }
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