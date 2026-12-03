#include <bits/stdc++.h>
using namespace std;

// Function to calculate nCr (combinations)
long long nCr(int n, int r) {
    if (r > n || r < 0) return 0;
    if (r == 0 || r == n) return 1;
    if (r > n - r) r = n - r;
    long long res = 1;
    for (int i = 1; i <= r; ++i) {
        res = res * (n - i + 1) / i;
    }
    return res;
}

void solve() {
    vector<int> scores(11);
    for (int i = 0; i < 11; ++i) {
        cin >> scores[i];
    }
    int k;
    cin >> k;

    // Sort in descending order to easily pick the largest scores
    sort(scores.rbegin(), scores.rend());

    // The threshold score for the k-th player
    int threshold = scores[k - 1];

    // Count how many times the threshold score appears in the entire array
    int total_threshold_count = 0;
    for (int i = 0; i < 11; ++i) {
        if (scores[i] == threshold) {
            total_threshold_count++;
        }
    }

    // Count how many times the threshold score is needed among the top k players
    int needed_threshold_count = 0;
    for (int i = 0; i < k; ++i) {
        if (scores[i] == threshold) {
            needed_threshold_count++;
        }
    }

    // The answer is combinations of choosing 'needed_threshold_count' elements 
    // out of 'total_threshold_count' available elements.
    cout << nCr(total_threshold_count, needed_threshold_count) << "\n";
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