# [Even Equal Odd (EVEQODD)](https://www.codechef.com/problems/EVEQODD)
- **Difficulty Rating**: 1363
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given an array of size $2N$, containing a mix of even and odd numbers. We want to make the number of even elements equal to the number of odd elements (which means both counts must be equal to $N$). 

In one operation, we can choose any element $A[i]$ and:
1. If $A[i]$ is even, we can divide it by $2$ (i.e., $A[i] = A[i] / 2$).
2. If $A[i]$ is odd, we can multiply it by $2$ (i.e., $A[i] = 2 \times A[i]$).

We need to find the minimum number of operations required to make the count of even elements equal to the count of odd elements.

---

## Intuition & Mathematical Observation

Let the total number of elements be $2N$. We want the final array to contain exactly $N$ even numbers and $N$ odd numbers.

1. **Count Current Parities**: 
   First, we count how many even numbers and odd numbers currently exist in the array. Let these be `even_count` and `odd_count`.
   - If `even_count == odd_count`, no operations are needed. Output `0`.

2. **Case 1: `even_count > odd_count`**
   - We have too many even numbers and need to convert some even numbers into odd numbers.
   - To make an even number odd, we must divide it by $2$ repeatedly until it becomes odd. The number of operations required for a specific even number is equal to the number of times it is divisible by $2$ (its maximum power of $2$ dividing it).
   - To minimize the total operations, we should greedily pick the even numbers that require the fewest operations (i.e., those with the smallest powers of $2$).
   - We collect the powers of $2$ for all even numbers, sort them in ascending order, and sum the smallest `excess = even_count - N` values.

3. **Case 2: `even_count < odd_count`**
   - We have too many odd numbers and need to convert some odd numbers into even numbers.
   - Multiplying any odd number by $2$ makes it even. This takes exactly **1 operation** per number.
   - To minimize operations, we simply need to convert `needed = N - even_count` odd numbers into even numbers, which will each take $1$ operation. Thus, the answer is just `needed`.

---

## Complexity Analysis

- **Time Complexity**: 
  - Counting parities and finding the powers of $2$ for even numbers takes $O(N)$ time.
  - Sorting the powers of $2$ for the even numbers takes $O(K \log K)$ time, where $K$ is the number of even elements ($K \le 2N$).
  - Overall Time Complexity: $\mathcal{O}(N \log N)$ per test case.

- **Space Complexity**: 
  - We store the input array of size $2N$ and a list of powers of even numbers of size at most $2N$.
  - Overall Space Complexity: $\mathcal{O}(N)$ per test case.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int total_len = 2 * n;
    vector<int> a(total_len);
    int even_count = 0, odd_count = 0;
    vector<int> even_powers;

    for (int i = 0; i < total_len; ++i) {
        cin >> a[i];
        if (a[i] % 2 == 0) {
            even_count++;
            int temp = a[i];
            int power = 0;
            while (temp % 2 == 0) {
                power++;
                temp /= 2;
            }
            even_powers.push_back(power);
        } else {
            odd_count++;
        }
    }

    if (even_count == odd_count) {
        cout << 0 << "\n";
        return;
    }

    if (even_count > odd_count) {
        // We need to convert some evens to odds.
        // To do this with minimum operations, we should pick evens with the smallest power of 2.
        int target = total_len / 2;
        int excess = even_count - target;
        sort(even_powers.begin(), even_powers.end());
        long long ops = 0;
        for (int i = 0; i < excess; ++i) {
            ops += even_powers[i];
        }
        cout << ops << "\n";
    } else {
        // We need to convert some odds to evens.
        // Each conversion from odd to even takes 1 operation (multiply by 2).
        int target = total_len / 2;
        int needed = target - even_count;
        cout << needed << "\n";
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
```