#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<string> programs(n);
    for (int i = 0; i < n; i++) {
        cin >> programs[i];
    }

    unordered_set<string> seen;
    string result = "";

    // Traverse from the most recently opened (end) to the first opened (start)
    for (int i = n - 1; i >= 0; i--) {
        if (seen.find(programs[i]) == seen.end()) {
            seen.insert(programs[i]);
            // Append the last two characters
            int len = programs[i].length();
            result += programs[i].substr(len - 2, 2);
        }
    }

    cout << result << "\n";

    return 0;
}