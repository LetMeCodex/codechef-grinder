#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long N, S;
    if (!(cin >> N >> S)) return;

    // We want to minimize the number of 5-set matches, let's call it x.
    // Iterate over x from 0 to N.
    for (long long x = 0; x <= N; ++x) {
        long long rem_matches = N - x;
        long long rem_sets = S - 5 * x;
        
        // The remaining matches (rem_matches) can only be 3-set or 4-set matches.
        // Thus, the total sets for these matches must be between 3 * rem_matches and 4 * rem_matches.
        if (rem_sets >= 3 * rem_matches && rem_sets <= 4 * rem_matches) {
            cout << x << "\n";
            return;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Single test case as per the problem description
    solve();
    
    return 0;
}