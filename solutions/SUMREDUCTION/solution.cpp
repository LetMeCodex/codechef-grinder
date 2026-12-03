#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    while (a.size() > 1) {
        bool merged = false;
        for (int i = 0; i < a.size(); ++i) {
            for (int j = i + 1; j < a.size(); ++j) {
                if ((a[i] & a[j]) == 0) {
                    long long sum = a[i] + a[j];
                    a.erase(a.begin() + j);
                    a.erase(a.begin() + i);
                    a.push_back(sum);
                    merged = true;
                    break;
                }
            }
            if (merged) break;
        }
        if (!merged) {
            cout << "No\n";
            return;
        }
    }
    cout << "Yes\n";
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