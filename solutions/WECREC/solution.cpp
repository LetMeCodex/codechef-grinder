#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N, X, K;
    cin >> N >> X >> K;
    
    map<int, int, greater<int>> score_counts;
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        score_counts[a]++;
    }
    
    int eligible_count = 0;
    int clusters_counted = 0;
    
    for (auto const& [score, count] : score_counts) {
        if (clusters_counted < K) {
            eligible_count += count;
            clusters_counted++;
        } else {
            break;
        }
    }
    
    cout << min(eligible_count, X) << "\n";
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