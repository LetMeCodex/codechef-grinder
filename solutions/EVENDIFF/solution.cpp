#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int even_count = 0;
    int odd_count = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a % 2 == 0) {
            even_count++;
        } else {
            odd_count++;
        }
    }
    // All pairwise differences are even if and only if 
    // either all numbers are even or all numbers are odd.
    // To minimize operations, we should change the minority parity to match the majority parity.
    cout << min(even_count, odd_count) << "\n";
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