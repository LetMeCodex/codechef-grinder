#include <bits/stdc++.h>
using namespace std;

// Function to count the number of set bits (1s) in the binary representation of x
int countSetBits(int x) {
    int count = 0;
    while (x > 0) {
        count += (x & 1);
        x >>= 1;
    }
    return count;
}

void solve() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i];
    }

    // We can swap P[i] and P[j] if they have the same number of set bits.
    // This means within each group of elements having the same number of set bits,
    // we can rearrange them in any order.
    // For the entire array to be sortable, every element P[i] must end up in its
    // correct sorted position (which is i + 1, since it's a permutation of 1 to N).
    // Thus, P[i] and its target sorted value (i + 1) must have the same number of set bits.
    
    bool possible = true;
    for (int i = 0; i < n; i++) {
        int target = i + 1;
        if (countSetBits(p[i]) != countSetBits(target)) {
            possible = false;
            break;
        }
    }

    if (possible) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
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