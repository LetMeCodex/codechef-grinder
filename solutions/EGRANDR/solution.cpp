#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    long long sum = 0;
    bool has_fail = false;
    bool has_five = false;
    
    for (int i = 0; i < n; ++i) {
        int score;
        cin >> score;
        sum += score;
        if (score == 2) {
            has_fail = true;
        }
        if (score == 5) {
            has_five = true;
        }
    }
    
    // Check conditions:
    // 1. No failed exams (no grade of 2)
    // 2. At least one full score (grade of 5)
    // 3. GPA not less than 4.0 (sum / n >= 4.0 -> sum >= 4 * n)
    if (!has_fail && has_five && (sum >= 4LL * n)) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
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