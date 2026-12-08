#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    
    int n = s.length();
    int compressed_len = 0;
    
    int i = 0;
    while (i < n) {
        char c = s[i];
        int count = 0;
        while (i < n && s[i] == c) {
            count++;
            i++;
        }
        
        // Character takes 1 space, count takes digits of count
        compressed_len += 1;
        int temp = count;
        while (temp > 0) {
            compressed_len++;
            temp /= 10;
        }
    }
    
    if (compressed_len < n) {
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