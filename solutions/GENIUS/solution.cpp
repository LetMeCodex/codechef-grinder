#include <iostream>

using namespace std;

void solve() {
    long long n, x;
    cin >> n >> x;

    long long a = x / 3;
    long long rem = x % 3;
    if (rem != 0) {
        a++;
    }

    long long score_from_a = a * 3;
    long long b = score_from_a - x;
    long long c = n - (a + b);

    if (a + b <= n && c >= 0 && a >= 0 && b >= 0) {
        cout << "YES\n";
        cout << a << " " << b << " " << c << "\n";
    } else {
        cout << "NO\n";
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