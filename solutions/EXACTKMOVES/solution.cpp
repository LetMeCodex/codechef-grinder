#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    
    // In each move, Chef can climb 1 or 2 steps.
    // To reach step N in exactly K moves:
    // The minimum height he can reach in K moves is K (all moves of 1 step).
    // The maximum height he can reach in K moves is 2 * K (all moves of 2 steps).
    // Also, he cannot overshoot N, so K must be <= N.
    // Wait, if K > N, he can't even make K moves of size 1 without exceeding N,
    // because the minimum total for K moves is K (since each move is at least 1).
    // Thus, we need K <= N <= 2 * K.
    
    if (n >= k && n <= 2 * k) {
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