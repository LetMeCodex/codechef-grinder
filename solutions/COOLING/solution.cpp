#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> pies(n);
    vector<int> racks(n);
    
    for (int i = 0; i < n; ++i) {
        cin >> pies[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> racks[i];
    }
    
    // Sort both pies and racks to use a greedy approach
    sort(pies.begin(), pies.end());
    sort(racks.begin(), racks.end());
    
    int pie_idx = 0;
    int rack_idx = 0;
    int count = 0;
    
    // Match each pie with the smallest possible rack that can hold it
    while (pie_idx < n && rack_idx < n) {
        if (pies[pie_idx] <= racks[rack_idx]) {
            count++;
            pie_idx++;
            rack_idx++;
        } else {
            // If the current rack cannot hold the pie, try the next rack
            rack_idx++;
        }
    }
    
    cout << count << "\n";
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