#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    vector<bool> destroyed(n, false);

    for (int i = 0; i < n; ++i) {
        if (s[i] == '1') {
            destroyed[i] = true;
            if (i > 0) {
                destroyed[i - 1] = true;
            }
            if (i < n - 1) {
                destroyed[i + 1] = true;
            }
        }
    }

    int safe_count = 0;
    for (int i = 0; i < n; ++i) {
        if (!destroyed[i]) {
            safe_count++;
        }
    }

    cout << safe_count << "\n";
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