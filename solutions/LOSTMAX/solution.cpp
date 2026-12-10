#include <bits/stdc++.h>
using namespace std;

void solve() {
    string line;
    getline(cin, line);
    if (line.empty()) {
        getline(cin, line);
    }
    
    stringstream ss(line);
    vector<long long> nums;
    long long val;
    while (ss >> val) {
        nums.push_back(val);
    }
    
    int n = nums.size() - 1;
    vector<long long> actual_nums;
    bool removed = false;
    
    for (long long x : nums) {
        if (!removed && x == n) {
            removed = true;
        } else {
            actual_nums.push_back(x);
        }
    }
    
    long long max_val = *max_element(actual_nums.begin(), actual_nums.end());
    cout << max_val << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        string dummy;
        getline(cin, dummy); // consume newline after t
        while (t--) {
            solve();
        }
    }
    return 0;
}