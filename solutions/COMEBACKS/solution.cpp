#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    set<int> seen;
    int comebacks = 0;

    for (int i = 0; i < n; i++) {
        if (i > 0 && a[i] != a[i - 1]) {
            if (seen.count(a[i])) {
                comebacks++;
            }
        }
        seen.insert(a[i]);
    }

    cout << comebacks << "\n";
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