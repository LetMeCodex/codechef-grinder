#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long A1, B1, A2, B2;
    cin >> A1 >> B1 >> A2 >> B2;

    // Let's analyze the net change in total value in terms of a common unit, or use modulo arithmetic.
    // Gold = 5 Silver. Let's represent everything in terms of silver (or a weighted sum).
    // Op 1: Gold -> 5 Silver. Net change in Gold: -1, Net change in Silver: +5.
    //       If we assign value 5 to Gold and 1 to Silver:
    //       Initial value: 5 * A1 + B1
    //       Op 1: -5 + 5 = 0 change in total value.
    // Op 2: 5 Silver -> Gold. Net change: +5 - 5 = 0 change in total value.
    // Op 3: Discard 1 Gold and 1 Silver. Net change in Gold: -1, Net change in Silver: -1.
    //       Change in total value: 5 * (-1) + 1 * (-1) = -6.
    //
    // Therefore, any valid operation either preserves the invariant (5*A + B) or decreases it by a multiple of 6.
    // Thus, (5*A1 + B1) - (5*A2 + B2) must be non-negative and divisible by 6.
    
    long long val1 = 5 * A1 + B1;
    long long val2 = 5 * A2 + B2;

    if (val1 < val2) {
        cout << "NO\n";
        return;
    }

    if ((val1 - val2) % 6 != 0) {
        cout << "NO\n";
        return;
    }

    // Also, every operation maintains the parity of (A + B)? Wait, let's check:
    // Op 1: A decreases by 1, B increases by 5. Change in (A+B) = -1 + 5 = +4 (even).
    // Op 2: A increases by 1, B decreases by 5. Change in (A+B) = +1 - 5 = -4 (even).
    // Op 3: A decreases by 1, B decreases by 1. Change in (A+B) = -2 (even).
    // In all operations, the parity of (A + B) remains invariant!
    // Therefore, (A1 + B1) and (A2 + B2) must have the same parity.
    
    if ((A1 + B1 - (A2 + B2)) % 2 != 0) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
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