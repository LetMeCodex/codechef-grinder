#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    if (!(cin >> N)) return;
    vector<long long> A(N);
    long long min_cost = -1;
    long long sum_A = 0;
    
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        sum_A += A[i];
        if (min_cost == -1 || A[i] < min_cost) {
            min_cost = A[i];
        }
    }
    
    // Strategy 1: Buy one of each directly
    long long ans = sum_A;
    
    // Strategy 2: Buy (2N - 1) of the cheapest marble and trade
    long long trade_all = (2LL * N - 1) * min_cost;
    ans = min(ans, trade_all);
    
    // Strategy 3: Hybrid approach - for each marble, choose between buying directly 
    // or buying 2 cheapest marbles and trading.
    long long hybrid_cost = 0;
    for (int i = 0; i < N; i++) {
        hybrid_cost += min(A[i], 2LL * min_cost);
    }
    ans = min(ans, hybrid_cost);
    
    cout << ans << "\n";
}

int main() {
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