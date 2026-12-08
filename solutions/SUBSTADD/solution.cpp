#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long x, y;
    cin >> n >> x >> y;
    
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    
    bool possible = true;
    for (int i = 0; i < n; i++) {
        long long diff = b[i] - a[i];
        if (diff != x && diff != y) {
            possible = false;
            break;
        }
    }
    
    if (possible) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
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