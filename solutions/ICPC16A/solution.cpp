#include <bits/stdc++.h>
using namespace std;

void solve() {
    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;

    if (x1 == x2) {
        if (y2 > y1) {
            cout << "up\n";
        } else {
            cout << "down\n";
        }
    } else if (y1 == y2) {
        if (x2 > x1) {
            cout << "right\n";
        } else {
            cout << "left\n";
        }
    } else {
        cout << "sad\n";
    }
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