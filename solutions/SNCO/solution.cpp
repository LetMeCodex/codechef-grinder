#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long A, X, B, Y;
    if (cin >> A >> X >> B >> Y) {
        long long total1 = A * X;
        long long total2 = B * Y;
        
        if (total1 == total2) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    
    return 0;
}