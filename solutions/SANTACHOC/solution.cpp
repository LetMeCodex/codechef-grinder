#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n, k;
    cin >> n >> k;
    long long total_chocolates = 0;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        total_chocolates += a;
    }

    // If total chocolates are less than the number of children, 
    // we cannot even give 1 chocolate to each child.
    if (total_chocolates < n) {
        cout << "NO\n";
        return;
    }

    // If total_chocolates >= n, we can distribute them such that 
    // each child has at least 1 chocolate. 
    // We want to check if we can make the difference between the 
    // maximum and minimum chocolates <= K.
    // To minimize the max-min difference for a fixed sum, we should distribute 
    // the chocolates as evenly as possible.
    // Let base = total_chocolates / n, and rem = total_chocolates % n.
    // The distribution will have 'rem' children with (base + 1) chocolates 
    // and (n - rem) children with 'base' chocolates.
    // The maximum chocolates any child will get is base + (rem > 0 ? 1 : 0).
    // The minimum chocolates any child will get is base.
    // Since base >= 1 (because total_chocolates >= n), the minimum condition (>= 1) is automatically satisfied.
    // The maximum difference between any two children in this optimal distribution 
    // will be (base + 1) - base = 1 if rem > 0, and base - base = 0 if rem == 0.
    // Wait, is that the max difference? 
    // The maximum possible value is base + 1 (if rem > 0) else base.
    // The minimum possible value is base.
    // So the maximum difference in the most balanced distribution is either 0 or 1.
    // But wait! Can we have a larger difference if K is large? 
    // Ah, the problem states: "The difference of chocolates between any pair of children is not more than K."
    // If we can achieve a difference of 0 or 1, and 0 or 1 <= K, then YES.
    // But what if K = 0? Then max difference must be 0, which requires total_chocolates % n == 0.
    // Wait, what if total_chocolates % n != and K == 0? Then max diff is 1, but K=0, so NO.
    // Actually, the most even distribution has max difference at most 1.
    // If K >= 1, we can always achieve max difference <= K as long as total_chocolates >= n, 
    // because the most even distribution has max difference 0 or 1, which is <= K.
    // If K == 0, we need the most even distribution to have max difference 0, 
    // which means total_chocolates must be a multiple of n (i.e., total_chocolates % n == 0).
    
    if (total_chocolates % n == 0) {
        cout << "YES\n";
    } else {
        if (k > 0) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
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