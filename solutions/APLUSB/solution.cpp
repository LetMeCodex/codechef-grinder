#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    // To make all elements of C equal to a constant K, we should pair the 
    // smallest elements of A with the largest elements of B, or vice-versa.
    // Specifically, if we sort A in ascending order and B in descending order,
    // then A[i] + B[i] must be constant for all i.
    sort(a.begin(), a.end());
    sort(b.rbegin(), b.rend());

    int target = a[0] + b[0];
    for (int i = 0; i < n; ++i) {
        if (a[i] + b[i] != target) {
            cout << -1 << "\n";
            return;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    for (int i = 0; i < n; ++i) {
        cout << b[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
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