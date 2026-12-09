#include <bits/stdc++.h>
using namespace std;

// Function to check if a number is palindromic
bool isPalindrome(int n) {
    int original = n;
    int reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + (n % 10);
        n /= 10;
    }
    return original == reversed;
}

void solve() {
    int l, r;
    cin >> l >> r;
    long long sum = 0;
    for (int i = l; i <= r; ++i) {
        if (isPalindrome(i)) {
            sum += i;
        }
    }
    cout << sum << "\n";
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