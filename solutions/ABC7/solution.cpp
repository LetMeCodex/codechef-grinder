#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> v; // {value, index_of_element}
    for (int i = 0; i < n; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        v.push_back({a, i});
        v.push_back({b, i});
        v.push_back({c, i});
    }

    sort(v.begin(), v.end());

    int m = v.size();
    int l = 0, r = 0;
    int distinct_count = 0;
    vector<int> freq(n, 0);
    int ans = 2e9;

    while (r < m) {
        if (freq[v[r].second] == 0) {
            distinct_count++;
        }
        freq[v[r].second]++;
        r++;

        while (distinct_count == n) {
            ans = min(ans, v[r - 1].first - v[l].first);
            freq[v[l].second]--;
            if (freq[v[l].second] == 0) {
                distinct_count--;
            }
            l++;
        }
    }

    cout << ans << "\n";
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