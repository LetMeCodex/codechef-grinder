#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int count1 = 0, count2 = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        if (a == 1) count1++;
        else count2++;
    }

    // If already good (either all 1s or all 2s)
    if (count1 == 0 || count2 == 0) {
        cout << 0 << "\n";
        return;
    }

    // If count1 is odd, the parity of count1 is odd. 
    // Since both operations change count1 by an even amount (+2 or -2),
    // we can never reach count1 = 0 (which is even). 
    // Thus, we cannot make all numbers 2s. We must make all numbers 1s.
    if (count1 % 2 != 0) {
        cout << count2 << "\n";
    } else {
        // If count1 is even, we can either make all numbers 2s (cost: count1 / 2)
        // or make all numbers 1s (cost: count2).
        cout << min(count1 / 2, count2) << "\n";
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