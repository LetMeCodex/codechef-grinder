#include <bits/stdc++.h>
using namespace std;

bool isValidChar(char c, int pos) {
    // pos is 0-indexed: even pos corresponds to 1st, 3rd, etc. (odd index in 1-based)
    // odd pos corresponds to 2nd, 4th, etc. (even index in 1-based)
    if (pos % 2 == 0) {
        return (c == 'u' || c == 'o');
    } else {
        return (c == 'w');
    }
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int max_len = 0;

    // Check all possible substrings
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            int len = j - i + 1;
            // Cute strings must have odd length
            if (len % 2 == 1) {
                bool cute = true;
                for (int k = i; k <= j; ++k) {
                    if (!isValidChar(s[k], k - i)) {
                        cute = false;
                        break;
                    }
                }
                if (cute) {
                    max_len = max(max_len, len);
                }
            }
        }
    }

    cout << max_len << "\n";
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