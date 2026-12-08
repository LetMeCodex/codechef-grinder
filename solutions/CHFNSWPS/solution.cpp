#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    map<long long, int> freq;
    long long global_min = 2e9 + 7;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        freq[a[i]]++;
        global_min = min(global_min, a[i]);
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
        freq[b[i]]++;
        global_min = min(global_min, b[i]);
    }

    // Check if the total frequency of each element is even
    for (auto const& [val, count] : freq) {
        if (count % 2 != 0) {
            cout << -1 << "\n";
            return;
        }
    }

    // Combine all elements and sort
    vector<long long> combined(2 * n);
    for (int i = 0; i < n; i++) combined[i] = a[i];
    for (int i = 0; i < n; i++) combined[n + i] = b[i];
    sort(combined.begin(), combined.end());

    // We only need to take unique elements that appear more times in one than the other,
    // or simply process the combined array where identical adjacent pairs cancel out.
    // Actually, a simpler way: count frequencies in A and B separately.
    map<long long, int> countA, countB;
    for (int i = 0; i < n; i++) countA[a[i]]++;
    for (int i = 0; i < n; i++) countB[b[i]]++;

    vector<long long> to_swap;
    for (auto const& [val, count] : countA) {
        int b_count = countB[val];
        int diff = count - b_count;
        if (diff % 2 != 0) {
            cout << -1 << "\n";
            return;
        }
        // If A has more of 'val' than B, we need to send some 'val's to B
        if (diff > 0) {
            for (int k = 0; k < diff / 2; k++) {
                to_swap.push_back(val);
            }
        }
    }

    for (auto const& [val, count] : countB) {
        int a_count = countA[val];
        int diff = count - a_count;
        if (diff > 0) {
            for (int k = 0; k < diff / 2; k++) {
                to_swap.push_back(val);
            }
        }
    }

    sort(to_swap.begin(), to_swap.end());
    // to_swap contains elements that need to be swapped. 
    // However, we can either swap directly or use the global minimum as an intermediary.
    // The number of elements to swap will be even.
    
    long long total_cost = 0;
    int m = to_swap.size();
    
    // We pair the smallest elements we want to get rid of with the global minimum.
    // Specifically, for each pair of elements in to_swap, we can either swap them directly 
    // (cost = smaller element) or route them through 2 * global_min.
    // Since to_swap is sorted, we take to_swap[i] and to_swap[m - 1 - i].
    // But wait, the standard optimal strategy:
    // Sort to_swap. We take the smallest elements and pair them.
    // Cost for two elements x and y (where x <= y) directly swapped is x.
    // Via global minimum: 2 * global_min.
    // So cost is min(to_swap[i], 2 * global_min).
    // We only need to iterate up to m/2 because we pair the smallest with the largest in to_swap.
    
    for (int i = 0; i < m / 2; i++) {
        long long direct = to_swap[i];
        long long indirect = 2 * global_min;
        total_cost += min(direct, indirect);
    }

    cout << total_cost << "\n";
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