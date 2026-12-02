#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s, t, u;
    cin >> s >> t >> u;

    // Find the shift K from the first character of S and T
    // Since all characters are shifted by the same K, 
    // (s[0] - 'a' + K) % 26 = t[0] - 'a'
    // K = (t[0] - s[0] + 26) % 26
    int k = (t[0] - s[0] + 26) % 26;

    // Apply ROT-K to string U
    string result = "";
    for (int i = 0; i < n; i++) {
        char shifted = 'a' + (u[i] - 'a' + k) % 26;
        result += shifted;
    }

    cout << result << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;
    while (q--) {
        solve();
    }

    return 0;
}