#include <bits/stdc++.h>
using namespace std;

void solve() {
    int D;
    cin >> D;
    string S;
    cin >> S;

    int current_present = 0;
    for (char c : S) {
        if (c == 'P') {
            current_present++;
        }
    }

    // Required attendance is at least 75%, which means ceil(0.75 * D)
    int required = (75 * D + 99) / 100;

    if (current_present >= required) {
        cout << 0 << "\n";
        return;
    }

    int proxies_needed = required - current_present;
    int proxies_added = 0;

    for (int i = 2; i <= D - 3; i++) {
        if (S[i] == 'A') {
            // Check if proxy is possible on day i (0-based index i means day i+1)
            // Condition: present on at least one of (i-1, i-2) AND at least one of (i+1, i+2)
            bool left_ok = (S[i - 1] == 'P' || S[i - 2] == 'P');
            bool right_ok = (S[i + 1] == 'P' || S[i + 2] == 'P');

            if (left_ok && right_ok) {
                S[i] = 'X'; // Mark as proxy
                proxies_added++;
                if (current_present + proxies_added >= required) {
                    cout << proxies_added << "\n";
                    return;
                }
            }
        }
    }

    if (current_present + proxies_added >= required) {
        cout << proxies_added << "\n";
    } else {
        cout << -1 << "\n";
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