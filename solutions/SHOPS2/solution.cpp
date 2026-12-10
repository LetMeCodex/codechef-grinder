#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    long long D;
    cin >> N >> D;
    
    vector<long long> A(N), B(N);
    long long sumA = 0, sumB = 0;
    
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        sumA += A[i];
    }
    
    for (int i = 0; i < N; i++) {
        cin >> B[i];
        sumB += B[i];
    }
    
    // Option 1: Buy all items from Shop 1
    long long cost1 = D + sumA;
    
    // Option 2: Buy all items from Shop 2
    long long cost2 = D + sumB;
    
    // Option 3: Buy each item from the cheaper of the two shops
    long long cost3 = 2 * D;
    for (int i = 0; i < N; i++) {
        cost3 += min(A[i], B[i]);
    }
    
    // The minimum cost among all valid strategies
    long long ans = min({cost1, cost2, cost3});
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