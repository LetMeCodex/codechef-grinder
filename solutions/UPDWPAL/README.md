# [Up-Down Palindrome (UPDWPAL)](https://www.codechef.com/problems/UPDWPAL)

- **Difficulty Rating**: 1375
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Given an array $A$ of size $N$, we want to determine if there exists an integer $X$ such that applying the following operation to every element transforms $A$ into a palindrome:
- If $A_i \le X$, it becomes $A_i + 1$.
- If $A_i > X$, it becomes $A_i - 1$.

We need to output `"Yes"` if such an integer $X$ exists, and `"No"` otherwise.

---

## Intuition & Mathematical Observation

For the array to become a palindrome after the operation, every symmetric pair $(A_i, A_{N-1-i})$ for $0 \le i < \lfloor N/2 \rfloor$ must become equal. Let $u = A_i$ and $v = A_{N-1-i}$.

1. **Already Equal ($u = v$)**: 
   If $u == v$, the elements are already equal and will undergo the exact same transformation (since $u \le X \iff v \le X$). Thus, they will remain equal regardless of $X$. These pairs impose no restriction on $X$.

2. **Not Equal ($u \neq v$)**: 
   Assume without loss of generality that $u < v$. For $u$ and $v$ to become equal after the operation, the smaller element $u$ must increase ($u' = u + 1$, which requires $u \le X$) and the larger element $v$ must decrease ($v' = v - 1$, which requires $v > X$).
   
   Setting their transformed values equal gives:
   $$u + 1 = v - 1 \implies v - u = 2$$
   
   If $|u - v| \neq 2$, it is impossible to make this pair equal with *any* single integer $X$. Hence, the answer is immediately `"No"`.

3. **Determining Valid Ranges for $X$**:
   If $|u - v| = 2$, let $M = \min(u, v)$. The conditions are:
   - $u \le X \implies M \le X$
   - $v > X \implies M + 2 > X \implies X \le M + 1$
   
   Thus, $X$ must lie in the integer range $[M, M + 1]$, meaning $X$ can only be either $M$ or $M + 1$.

4. **Intersection of Constraints**:
   Each mismatched pair that satisfies $|u - v| = 2$ restricts $X$ to a set of size at most $2$ ($\{M, M+1\}$). To satisfy all pairs simultaneously, we take the intersection of all allowed sets of $X$. If the intersection is non-empty, a valid $X$ exists (`"Yes"`), otherwise it does not (`"No"`).

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per testcase. We iterate through the array once up to $N/2$ and perform constant-time set operations (since the sets contain at most 2 elements).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as the size of the set storing candidate values of $X$ is at most $2$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    set<long long> possible_X;
    bool first = true;

    for (int i = 0; i < n / 2; ++i) {
        long long u = a[i];
        long long v = a[n - 1 - i];
        
        // If they are already equal, they impose no restriction on X.
        if (u == v) {
            continue;
        }
        
        // If the absolute difference is not 2, they can never be made equal.
        if (abs(u - v) != 2) {
            cout << "No\n";
            return;
        }
        
        long long M = min(u, v);
        set<long long> current_pair_X = {M, M + 1};

        if (first) {
            possible_X = current_pair_X;
            first = false;
        } else {
            set<long long> intersection;
            for (long long x : possible_X) {
                if (current_pair_X.count(x)) {
                    intersection.insert(x);
                }
            }
            possible_X = intersection;
            if (possible_X.empty()) {
                cout << "No\n";
                return;
            }
        }
    }

    cout << "Yes\n";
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