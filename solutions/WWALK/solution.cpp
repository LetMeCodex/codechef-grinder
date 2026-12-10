#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    long long pos_a = 0, pos_b = 0;
    long long weird_dist = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] == b[i] && pos_a == pos_b) {
            weird_dist += a[i];
        }
        pos_a += a[i];
        pos_b += b[i];
    }

    cout << weird_dist << "\n";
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