#include <iostream>
#include <algorithm>

using namespace std;

void solve() {
    int n, x;
    cin >> n >> x;
    int max_candies = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a % x == 0) {
            max_candies = max(max_candies, a);
        }
    }
    cout << max_candies << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}