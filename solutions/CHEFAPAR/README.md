# [Chef and His Apartment Dues (CHEFAPAR)](https://www.codechef.com/problems/CHEFAPAR)

- **Difficulty Rating**: 1238
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Chef has lived in his apartment for $N$ months. For each month, we are given whether he paid his rent on time (`1`) or not (`0`). 
There are two types of financial penalties/dues associated with the apartment:
1. **Unpaid Rent:** Each month rent is not paid incurs a base due of **1000 rupees**.
2. **Fine for Late Payment:** Chef is required to pay a fine of **100 rupees** for *each* month he has ever missed a payment, regardless of when he clears the past dues. Specifically:
   - Any month that starts as unpaid (`0`) immediately incurs the 100 rupee fine.
   - Any month where rent is paid late (i.e., Chef pays `1` in a month, but there is at least one previous month where he hasn't paid) also incurs a 100 rupee fine because that payment is applied to the earliest unpaid month, meaning that past month was effectively paid late.

We need to calculate the total amount Chef has to pay, which includes the sum of all unpaid rents and all incurred fines.

---

## Intuition & Mathematical Observation
As we iterate through the $N$ months chronologically:
- If we encounter a `0`, it means Chef missed the rent for this month. This adds `1` to our count of unpaid months (`unpaid_months++`) and simultaneously incurs a fine (`fine_count++`).
- If we encounter a `1`, it means Chef paid rent for this month. However, if there are any outstanding unpaid months (`unpaid_months > 0`), this current payment goes toward clearing the earliest unpaid month. Because that past month is being cleared *now* (late), it incurs a late fine (`fine_count++`).

After processing all $N$ months:
- The total unpaid rent amount is `unpaid_months * 1000`.
- The total fine amount is `fine_count * 100`.
- The total due is the sum of both values.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, since we iterate through the array of size $N$ exactly once.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array of months (which can be optimized to $\mathcal{O}(1)$ by processing the inputs on the fly, but $\mathcal{O}(N)$ easily fits within memory limits for typical constraints).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard input/output streams for speed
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
```