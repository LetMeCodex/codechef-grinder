#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    int max_b = 0;
    for (int i = 0; i < m; i++) {
        int b;
        cin >> b;
        max_b = max(max_b, b);
    }
    
    // Sorting the suffix of length max_b is equivalent to sorting 
    // the entire sequence of operations because any smaller suffix 
    // is fully contained within the suffix of length max_b.
    sort(a.end() - max_b, a.end());
    
    for (int i = 0; i < n; i++) {
        cout << a[i] << (i == n - 1 ? "" : " ");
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