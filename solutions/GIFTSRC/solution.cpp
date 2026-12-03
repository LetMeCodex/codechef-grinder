#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    long long x = 0, y = 0;
    // 'H' means horizontal axis (L/R), 'V' means vertical axis (U/D), 'N' means none.
    char last_axis = 'N'; 

    for (int i = 0; i < n; ++i) {
        char move = s[i];
        char current_axis = 'N';

        if (move == 'L' || move == 'R') {
            current_axis = 'H';
        } else if (move == 'U' || move == 'D') {
            current_axis = 'V';
        }

        // If the current move is along a different axis than the last executed move,
        // we execute it and update the last axis.
        if (current_axis != last_axis) {
            if (move == 'L') x--;
            else if (move == 'R') x++;
            else if (move == 'U') y++;
            else if (move == 'D') y--;

            last_axis = current_axis;
        }
    }

    cout << x << " " << y << "\n";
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