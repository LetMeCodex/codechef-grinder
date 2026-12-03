#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int total_len = 2 * n;
    vector<int> a(total_len);
    int even_count = 0, odd_count = 0;
    vector<int> even_powers;

    for (int i = 0; i < total_len; ++i) {
        cin >> a[i];
        if (a[i] % 2 == 0) {
            even_count++;
            int temp = a[i];
            int power = 0;
            while (temp % 2 == 0) {
                power++;
                temp /= 2;
            }
            even_powers.push_back(power);
        } else {
            odd_count++;
        }
    }

    if (even_count == odd_count) {
        cout << 0 << "\n";
        return;
    }

    if (even_count > odd_count) {
        // We need to convert some evens to odds.
        // To do this with minimum operations, we should pick evens with the smallest power of 2.
        int target = total_len / 2;
        int excess = even_count - target;
        sort(even_powers.begin(), even_powers.end());
        long long ops = 0;
        for (int i = 0; i < excess; ++i) {
            ops += even_powers[i];
        }
        cout << ops << "\n";
    } else {
        // We need to convert some odds to evens.
        // Each conversion from odd to even takes 1 operation (multiply by 2).
        int target = total_len / 2;
        int needed = target - even_count;
        cout << needed << "\n";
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