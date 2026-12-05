#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    
    vector<long long> max_tastiness(m + 1, 0);
    vector<int> used_days;
    used_days.reserve(n);
    
    for (int i = 0; i < n; ++i) {
        int d;
        long long v;
        cin >> d >> v;
        if (max_tastiness[d] == 0) {
            used_days.push_back(d);
        }
        if (v > max_tastiness[d]) {
            max_tastiness[d] = v;
        }
    }
    
    long long first_max = 0, second_max = 0;
    
    for (int d : used_days) {
        long long v = max_tastiness[d];
        if (v > first_max) {
            second_max = first_max;
            first_max = v;
        } else if (v > second_max) {
            second_max = v;
        }
    }
    
    cout << first_max + second_max << "\n";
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