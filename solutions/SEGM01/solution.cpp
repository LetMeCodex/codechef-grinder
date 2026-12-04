#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    
    int first_one = -1;
    int last_one = -1;
    int count_ones = 0;
    
    for (int i = 0; i < s.length(); ++i) {
        if (s[i] == '1') {
            if (first_one == -1) {
                first_one = i;
            }
            last_one = i;
            count_ones++;
        }
    }
    
    if (count_ones == 0) {
        cout << "NO\n";
        return;
    }
    
    // Check if all characters between first_one and last_one are '1'
    bool valid = true;
    for (int i = first_one; i <= last_one; ++i) {
        if (s[i] == '0') {
            valid = false;
            break;
        }
    }
    
    if (valid) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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