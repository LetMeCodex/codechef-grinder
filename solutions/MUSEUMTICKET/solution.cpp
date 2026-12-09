#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // To visit the museum on each of the next N days, we need N tickets in total.
    // A ticket bought on day i can be used on day i or any later day.
    // This means if we buy tickets on day i, we can use them on day i, i+1, ..., n.
    // Essentially, to have enough tickets by day i (for all previous days + day i),
    // the minimum cost to maintain a valid suffix or prefix is often related to running minimums.
    // More simply, at day i, the best price we could have paid for any ticket up to day i 
    // is the minimum price seen so far: min_{1 <= j <= i} A[j].
    // Wait, is it just the prefix minimum? 
    // Let's re-read: "A ticket bought on day i can be used on day i or on any later day."
    // This means on day i, we can buy tickets for future days as well, but at price A[i].
    // If we want to minimize the total cost for N visits, we can process from right to left (or left to right).
    // Actually, min_{1 <= j <= i} A[j] is the cheapest ticket available up to day i. 
    // Can we buy all N tickets on the day where A[i] is globally minimum? 
    // No, a ticket bought on day j can only be used on days >= j. 
    // So if we buy a ticket on day j, it can cover some day i >= j.
    // This is equivalent to: for each day i (from 1 to N), we need to have a ticket.
    // If we maintain the running minimum of A[j] for j <= i, say `curr_min`, 
    // does buying at `curr_min` always work? 
    // Let's check Sample 1: 3, 1, 2.
    // Day 1: A[1] = 3. Min so far = 3.
    // Day 2: A[2] = 1. Min so far = min(3, 1) = 1.
    // Day 3: A[3] = 2. Min so far = min(1, 2) = 1.
    // If we take the sum of prefix minimums: 3 + 1 + 1 = 5. Matches sample output!
    // Sample 2: 2, 7, 3, 5.
    // Prefix mins: 2, min(2,7)=2, min(2,3)=2, min(2,5)=2. Sum = 2+2+2+2 = 8. Matches sample output!
    // Sample 3: 4, 6, 2, 7, 1.
    // Prefix mins: 4, 4, 2, 2, 1. Sum = 4 + 4 + 2 + 2 + 1 = 13. Matches sample output!
    // 
    // Why does running minimum work?
    // At each day i, we need 1 ticket for day i. We can either buy it on day i (cost A[i]), 
    // or we could have bought it on some earlier day j < i and saved it (cost A[j]).
    // To minimize the cost for day i, we should pick the minimum A[j] for all j <= i.
    // Since we need one ticket for each of the N days, the total minimum cost is simply the sum of prefix minimums of A.
    
    long long total_cost = 0;
    long long current_min = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        current_min = min(current_min, a[i]);
        total_cost += current_min;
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