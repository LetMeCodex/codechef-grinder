#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    bool has_even = false;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a % 2 == 0) {
            has_even = true;
        }
    }
    
    // If there is any even number in the array, any multiple of it will also be even.
    // Thus, we cannot find an odd number that is a multiple of all elements.
    if (has_even) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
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