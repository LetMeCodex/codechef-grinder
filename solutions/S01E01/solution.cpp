#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    // We need to divide N cookies among 6 friends such that:
    // 1. Each friend gets at least one cookie.
    // 2. No two friends get the same number of cookies.
    // To minimize the total number of cookies needed for 6 friends with distinct positive amounts,
    // the smallest possible distinct quantities are 1, 2, 3, 4, 5, 6.
    // The sum of these minimum quantities is 1 + 2 + 3 + 4 + 5 + 6 = 21.
    // Therefore, N must be at least 21.
    
    if (n >= 21) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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