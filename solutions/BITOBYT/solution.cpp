#include <iostream>

using namespace std;

void solve() {
    long long n;
    cin >> n;
    
    // Each full cycle takes 26 ms (2 for bit, 8 for nibble, 16 for byte)
    long long cycle = (n - 1) / 26;
    long long rem = (n - 1) % 26;
    
    long long multiplier = 1LL << cycle;
    
    long long bits = 0, nibbles = 0, bytes = 0;
    
    if (rem < 2) {
        bits = multiplier;
    } else if (rem < 10) { // 2 + 8 = 10
        nibbles = multiplier;
    } else {
        bytes = multiplier;
    }
    
    cout << bits << " " << nibbles << " " << bytes << "\n";
}

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}