#include <iostream>
#include <vector>

using namespace std;

// Function to check if a number is a power of 2
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

void solve() {
    int n;
    cin >> n;

    // If N is 1, the permutation is just {1}
    if (n == 1) {
        cout << 1 << "\n";
        return;
    }

    // If N is a power of 2 greater than 1, it's impossible
    if (isPowerOfTwo(n)) {
        cout << -1 << "\n";
        return;
    }

    // Base case for N = 3
    if (n == 3) {
        cout << "2 3 1\n";
        return;
    }

    // For N >= 5
    cout << "2 3 1 5 4";
    
    int i = 6;
    while (i <= n) {
        if (isPowerOfTwo(i)) {
            // If i is a power of 2, we print i+1 then i
            cout << " " << i + 1 << " " << i;
            i += 2;
        } else {
            cout << " " << i;
            i++;
        }
    }
    cout << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}