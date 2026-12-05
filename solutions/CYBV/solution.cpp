#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for competitive programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        long long n, k;
        cin >> n >> k;
        // The minimum number of weapons a kid cyborg can have is equivalent to 
        // the floor division of K by N when K weapons are distributed as evenly as possible.
        cout << k / n << "\n";
    }

    return 0;
}