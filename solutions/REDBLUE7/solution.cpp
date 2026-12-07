#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // Sort the array in descending order
    sort(a.rbegin(), a.rend());
    
    // To maximize S_R * C_B + S_B * C_R, we should put the largest elements
    // either all in one color or split them such that one color gets the largest elements
    // and the other gets the rest.
    // Actually, let's analyze the expression: S_R * C_B + S_B * C_R.
    // Let C_R = k, then C_B = N - k.
    // S_R is the sum of k largest elements, S_B is the sum of the remaining N - k elements.
    // We want to maximize sum_{i=1}^{k} A_i * (N - k) + sum_{i=k+1}^{N} A_i * k
    // across all possible k from 1 to N-1.
    
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + a[i];
    }
    
    long long max_val = -1e18; // Use a very small number for initialization
    
    for (int k = 1; k < n; k++) {
        long long s_r = pref[k];
        long long s_b = pref[n] - pref[k];
        long long c_r = k;
        long long c_b = n - k;
        
        long long val = s_r * c_b + s_b * c_r;
        max_val = max(max_val, val);
    }
    
    cout << max_val << "\n";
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