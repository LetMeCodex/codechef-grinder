#include <bits/stdc++.h>
using namespace std;

void solve() {
    int a[5];
    for (int i = 0; i < 5; ++i) {
        cin >> a[i];
    }
    
    int count60 = 0;
    int count30 = 0;
    
    for (int i = 0; i < 5; ++i) {
        if (a[i] >= 60) {
            count60++;
        }
        if (a[i] >= 30) {
            count30++;
        }
    }
    
    if (count60 >= 2 && count30 >= 4) {
        cout << "Pass\n";
    } else {
        cout << "Fail\n";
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