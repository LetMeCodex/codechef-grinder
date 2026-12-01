#include <bits/stdc++.h> // Includes iostream, vector, unordered_map, algorithm etc.

// Using namespace std; as requested by problem instructions
using namespace std;

void solve() {
    int n;
    cin >> n;
    unordered_map<int, int> counts; // Using unordered_map for optimal average time complexity
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        counts[x]++;
    }

    int max_freq = 0;
    // Iterate through the map to find the maximum frequency
    // 'pair' is a std::pair<const int, int> where 'first' is the element value and 'second' is its frequency.
    for (auto const& pair : counts) {
        max_freq = max(max_freq, pair.second); // Using std::max without std:: prefix due to using namespace std;
    }

    // The condition for a valid rearrangement is that the maximum frequency
    // of any element must not exceed (N + 1) / 2.
    // This is a standard result for problems asking to arrange elements
    // such that no two identical elements are adjacent.
    // Integer division (N + 1) / 2 correctly computes ceil(N / 2.0).
    // For example:
    // N=5: (5+1)/2 = 3. ceil(5/2.0) = ceil(2.5) = 3.
    // N=4: (4+1)/2 = 2. ceil(4/2.0) = ceil(2.0) = 2.
    if (max_freq <= (n + 1) / 2) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    // Fast I/O as requested by problem instructions
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases
    while (t--) { // Loop through each test case
        solve();
    }

    return 0;
}