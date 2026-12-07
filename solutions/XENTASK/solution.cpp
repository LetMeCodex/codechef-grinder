#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> y[i];
    }

    long long time1 = 0; // Option 1: Xenny does even indices (0-based: 0, 2, 4...), Yana does odd indices (1, 3, 5...)
    long long time2 = 0; // Option 2: Yana does even indices (0, 2, 4...), Xenny does odd indices (1, 3, 5...)

    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            time1 += x[i];
            time2 += y[i];
        } else {
            time1 += y[i];
            time2 += x[i];
        }
    }

    cout << min(time1, time2) << "\n";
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