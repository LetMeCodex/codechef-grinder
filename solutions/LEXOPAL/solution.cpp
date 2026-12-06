#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    int n = s.length();
    int l = 0, r = n - 1;
    bool possible = true;

    while (l <= r) {
        if (s[l] == '.' && s[r] == '.') {
            s[l] = 'a';
            s[r] = 'a';
        } else if (s[l] == '.') {
            s[l] = s[r];
        } else if (s[r] == '.') {
            s[r] = s[l];
        } else if (s[l] != s[r]) {
            possible = false;
            break;
        }
        l++;
        r--;
    }

    if (possible) {
        cout << s << "\n";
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