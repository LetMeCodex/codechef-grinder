#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> b(n);
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    if (n == 1) {
        cout << "YES\n";
        return;
    }

    int current_min = b[0];
    int current_max = b[0];
    bool possible = true;

    for (int i = 1; i < n; i++) {
        // To satisfy the condition for B[i], B[i] must be either
        // the current minimum (if we picked min) OR
        // the current maximum (if we picked max).
        // Wait, if we pick min, B[i] becomes min(current_min, A_i), which means B[i] <= current_min.
        // Actually, let's maintain the running minimum and running maximum of the constructed array A.
        // But we don't know A_i, we only know B_i!
        // Notice that B_i can be obtained by either:
        // 1. Setting A_i = B_i such that B_i extends the max (i.e., B_i >= current_max)
        // 2. Setting A_i = B_i such that B_i extends the min (i.e., B_i <= current_min)
        // Wait, is it that simple? 
        // Let's re-read: B_i = max(A_1..A_i) or min(A_1..A_i).
        // This means B_i is *either* the prefix maximum *or* the prefix minimum at step i.
        // Let MIN_i be min(A_1..A_i) and MAX_i be max(A_1..A_i).
        // Then B_i must equal MIN_i or MAX_i.
        // Furthermore, MIN_i = min(MIN_{i-1}, A_i) and MAX_i = max(MAX_{i-1}, A_i).
        // Since B_i is chosen as *either* MIN_i or MAX_i, let's see what values A_i could be.
        // If B_i is the max, then B_i = max(MAX_{i-1}, A_i), which implies B_i >= MAX_{i-1}, and we can just set A_i = B_i.
        // If B_i is the min, then B_i = min(MIN_{i-1}, A_i), which implies B_i <= MIN_{i-1}, and we can just set A_i = B_i.
        // So B_i is valid if and only if B_i >= MAX_{i-1} OR B_i <= MIN_{i-1}.
        // And then we update MIN_i = min(MIN_{i-1}, B_i) and MAX_i = max(MAX_{i-1}, B_i).
    
        if (b[i] >= current_max || b[i] <= current_min) {
            current_max = max(current_max, b[i]);
            current_min = min(current_min, b[i]);
        } else {
            possible = false;
            break;
        }
    }

    if (possible) {
        cout << "YES\n";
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