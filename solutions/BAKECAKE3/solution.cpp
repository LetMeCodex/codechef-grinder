#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int max_a = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        max_a = max(max_a, a[i]);
    }

    long long max_profit = 0;

    // X can range from 0 to max(A_i)
    for (int x = 0; x <= max_a; ++x) {
        long long total_sold = 0;
        for (int i = 0; i < n; ++i) {
            total_sold += min(x, a[i]);
        }
        long long revenue = total_sold * 50;
        long long cost = (long long)n * x * 30;
        long long profit = revenue - cost;
        max_profit = max(max_profit, profit);
    }

    cout << max_profit << "\n";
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