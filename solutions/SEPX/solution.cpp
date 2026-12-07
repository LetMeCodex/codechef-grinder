#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long x;
    cin >> n >> x;
    
    bool has_less = false;
    bool has_greater = false;
    bool has_equal = false;
    
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        if (a < x) {
            has_less = true;
        } else if (a > x) {
            has_greater = true;
        } else {
            has_equal = true;
        }
    }
    
    if (!has_less || !has_greater || has_equal) {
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