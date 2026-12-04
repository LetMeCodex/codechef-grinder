#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    map<int, int> freq;
    int zeros = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] == 0) {
            zeros++;
        } else {
            freq[a[i]]++;
        }
    }
    
    // To maximize the number of pairs, we should assign all zeros
    // to the most frequent non-zero element already present in the array.
    // If there are no non-zero elements, we can assign all zeros to a single positive integer (e.g., 1).
    
    int max_freq_val = 0;
    int max_freq = 0;
    for (auto const& [val, count] : freq) {
        if (count > max_freq) {
            max_freq = count;
            max_freq_val = val;
        }
    }
    
    // Add all zeros to the element with maximum frequency
    freq[max_freq_val] += zeros;
    
    long long total_pairs = 0;
    for (auto const& [val, count] : freq) {
        if (count >= 2) {
            total_pairs += (long long)count * (count - 1) / 2;
        }
    }
    
    cout << total_pairs << "\n";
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