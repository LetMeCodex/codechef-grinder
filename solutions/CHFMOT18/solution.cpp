#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long S, N;
    cin >> S >> N;

    if (S == 1) {
        cout << 1 << "\n";
        return;
    }

    if (S % 2 == 0) {
        if (S <= N) {
            cout << 1 << "\n";
        } else {
            long long ans = S / N;
            if (S % N != 0) {
                ans += 1;
            }
            cout << ans << "\n";
        }
    } else {
        // S is odd
        // We use one coin of value 1, and the remaining amount is S - 1 (which is even)
        S -= 1;
        if (S == 0) {
            cout << 1 << "\n";
        } else if (S <= N) {
            cout << 2 << "\n";
        } else {
            long long ans = S / N;
            if (S % N != 0) {
                ans += 1;
            }
            cout << ans + 1 << "\n";
        }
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