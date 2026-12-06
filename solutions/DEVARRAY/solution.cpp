#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    long long min_val = LLONG_MAX;
    long long max_val = LLONG_MIN;

    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        if (a < min_val) min_val = a;
        if (a > max_val) max_val = a;
    }

    while (q--) {
        long long t;
        cin >> t;
        if (t >= min_val && t <= max_val) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}