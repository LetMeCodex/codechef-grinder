#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        long long unpaid_months = 0;
        long long fine_count = 0;

        for (int i = 0; i < n; i++) {
            if (a[i] == 0) {
                unpaid_months++;
                fine_count++;
            } else {
                // If there was any previous unpaid month, this payment (1) 
                // is considered for the earliest unpaid month, meaning 
                // that unpaid month incurs a fine of 100 because it was paid late.
                if (unpaid_months > 0) {
                    fine_count++;
                }
            }
        }

        long long total_due = (unpaid_months * 1000) + (fine_count * 100);
        cout << total_due << "\n";
    }

    return 0;
}