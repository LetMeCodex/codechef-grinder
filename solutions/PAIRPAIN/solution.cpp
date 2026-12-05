#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    long long count1 = 0;
    long long count2 = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] == 1) {
            count1++;
        } else if (a[i] == 2) {
            count2++;
        }
    }
    
    // Condition: A_i + A_j >= A_i * A_j
    // Let's analyze for positive integers:
    // If either A_i = 1 or A_j = 1:
    // 1 + X >= 1 * X  =>  1 + X >= X  which is ALWAYS TRUE for any positive X.
    // So any '1' paired with ANY other element in the array forms a valid pair.
    // Number of such pairs = count1 * (n - count1).
    // Also, all pairs among the '1's themselves are valid: count1 * (count1 - 1) / 2.
    // Total pairs involving at least one '1' = count1 * n - count1 * (count1 + 1) / 2.
    
    long long ans = 0;
    
    // Pairs where at least one element is 1
    ans += count1 * (n - count1);
    ans += count1 * (count1 - 1) / 2;
    
    // Now consider elements > 1.
    // If both A_i >= 2 and A_j >= 2:
    // A_i + A_j >= A_i * A_j
    // If both are 2: 2 + 2 = 4, 2 * 2 = 4 (Valid: 4 >= 4)
    // If one is 2 and the other is > 2 (say 3): 2 + 3 = 5, 2 * 3 = 6 (Invalid: 5 < 6)
    // If both are >= 3 (say 3 and 3): 3 + 3 = 6, 3 * 3 = 9 (Invalid: 6 < 9)
    // So among elements > 1, the ONLY valid pairs are between two 2s.
    // Number of pairs of 2s = count2 * (count2 - 1) / 2.
    
    ans += count2 * (count2 - 1) / 2;
    
    cout << ans << "\n";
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