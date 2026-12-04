#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    
    // Order must be C -> E -> S
    // This means we cannot have 'E' appearing before 'C',
    // 'S' appearing before 'C', or 'S' appearing before 'E'.
    // Equivalently, as we iterate through the string, the characters must be
    // in non-decreasing order: 'C' <= 'E' <= 'S' ASCII-wise.
    // ASCII values: 'C' = 67, 'E' = 69, 'S' = 83.
    // So 'C' < 'E' < 'S', which naturally matches the required order!
    
    bool possible = true;
    for (size_t i = 1; i < s.length(); ++i) {
        if (s[i] < s[i - 1]) {
            possible = false;
            break;
        }
    }
    
    if (possible) {
        cout << "yes\n";
    } else {
        cout << "no\n";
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