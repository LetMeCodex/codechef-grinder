#include <bits/stdc++.h>
using namespace std;

void solve() {
    string A, B;
    cin >> A >> B;
    
    // Frequency array for characters: 'a'-'z', 'A'-'Z', '0'-'9'
    // Total possible characters: 62 (26 lowercase + 26 uppercase + 10 digits)
    // We can map all characters using their ASCII values.
    // ASCII range: '0' (48) to 'z' (122). Size 128 is more than enough.
    int countA[128] = {0};
    int countB[128] = {0};
    
    for (char c : A) {
        countA[(int)c]++;
    }
    
    for (char c : B) {
        countB[(int)c]++;
    }
    
    long long common_length = 0;
    for (int i = 0; i < 128; i++) {
        common_length += min(countA[i], countB[i]);
    }
    
    cout << common_length << "\n";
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