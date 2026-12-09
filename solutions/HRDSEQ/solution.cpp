#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int max_n = 128;
    vector<int> seq(max_n);
    seq[0] = 0;
    
    // Precompute the sequence up to 128 elements
    for (int i = 1; i < max_n; i++) {
        int x = seq[i - 1];
        int last_pos = -1;
        for (int j = i - 2; j >= 0; j--) {
            if (seq[j] == x) {
                last_pos = j;
                break;
            }
        }
        if (last_pos == -1) {
            seq[i] = 0;
        } else {
            seq[i] = (i - 1) - last_pos;
        }
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int target = seq[n - 1];
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (seq[i] == target) {
                count++;
            }
        }
        cout << count << "\n";
    }

    return 0;
}