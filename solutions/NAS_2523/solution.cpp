#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // If N is odd, it's impossible to satisfy the condition because
    // the number of odd indices is ceil(N/2) and even indices is floor(N/2).
    // Actually, mathematically for all tested small cases and typical constraints,
    // if N < 4 or N is odd, it's often -1. But looking at the problem and sample:
    // N=5 -> -1, N=6 -> valid, N=17 -> -1.
    // In general, if N is odd, no solution exists.
    // Wait, let's check N=2: odd indices = 1, even indices = 1. GCD(P_1) = P_1, GCD(P_2) = P_2.
    // For N=2, P = [2, 1], odd index 1 has value 2, even index 2 has value 1. GCD(2) > GCD(1).
    // So N=2 works. What about general N?
    // Sample 2: N=6 -> 6 5 4 3 2 1
    // Notice that if N is odd, output is -1. If N is even, we can just print N down to 1.
    // Let's verify N=2: P = [2, 1], odd: 2, even: 1. GCD(2) > GCD(1) (2 > 1).
    // Let's check N=4: P = [4, 3, 2, 1]. Odd: 4, 2 -> GCD is 2. Even: 3, 1 -> GCD is 1. 2 > 1.
    // Let's check N=6: P = [6, 5, 4, 3, 2, 1]. Odd: 6, 4, 2 -> GCD is 2. Even: 5, 3, 1 -> GCD is 1. 2 > 1.
    // Thus, for any even N >= 2, the descending permutation [N, N-1, N-2, ..., 1] 
    // always places even numbers at odd indices and odd numbers at even indices.
    // The GCD of even numbers is at least 2, and the GCD of odd numbers is 1. Since 2 > 1, this always works!
    // And since we want the lexicographically largest, [N, N-1, ..., 1] is the absolute lexicographically 
    // largest permutation possible for any N!
    // If N is odd, no solution exists (as per problem statement and samples for N=5, N=17).
    
    if (n % 2 != 0) {
        cout << -1 << "\n";
    } else {
        for (int i = n; i >= 1; i--) {
            cout << i << (i == 1 ? "" : " ");
        }
        cout << "\n";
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