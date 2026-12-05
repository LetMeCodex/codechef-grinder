#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (cin >> t) {
        while (t--) {
            long long n, k;
            cin >> n >> k;
            
            if (k == 0) {
                cout << 0 << " " << n << "\n";
            } else {
                long long each = n / k;
                long long teacher = n % k;
                cout << each << " " << teacher << "\n";
            }
        }
    }

    return 0;
}