#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s, t;
    cin >> s >> t;

    int extra_ones = 0; // count of S[i] == '1' and T[i] == '0'

    for (int i = 0; i < n; i++) {
        if (s[i] == '0' && t[i] == '1') {
            cout << "No\n";
            return;
        }
        if (s[i] == '1' && t[i] == '0') {
            extra_ones++;
        }
        // If s[i] == '1' and t[i] == '1', we keep it as '1'.
        // If s[i] == '0' and t[i] == '0', it stays '0'.
    }

    if (extra_ones % 2 == 0) {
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