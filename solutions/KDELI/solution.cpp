#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k, l;
    cin >> n >> k >> l;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // Sort the deliciousness in descending order
    sort(a.rbegin(), a.rend());

    long long total_deliciousness = 0;
    
    // We pick the 0-indexed items: (L - 1), (L - 1 + K), (L - 1 + 2K), ...
    for (int i = l - 1; i < n; i += k) {
        total_deliciousness += a[i];
    }

    cout << total_deliciousness << "\n";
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