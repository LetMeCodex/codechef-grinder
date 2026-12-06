# [Exact Marks (GENIUS)](https://www.codechef.com/problems/GENIUS)

- **Difficulty Rating**: 1291
- **Solved in**: 3 attempt(s)

---

## Problem Summary

Chef takes an exam consisting of $N$ multiple-choice questions. 
- For each correct answer, Chef gets $+3$ marks.
- For each incorrect answer, Chef gets $-1$ mark.
- For each unattempted question, Chef gets $0$ marks.

Given the total number of questions $N$ and the target score $X$, we need to determine if it is possible for Chef to achieve exactly $X$ marks. If it is possible, we also need to output the count of correct answers ($A$), incorrect answers ($B$), and unattempted questions ($C$).

---

## Intuition & Mathematical Observation

Let:
- $A$ be the number of correct answers.
- $B$ be the number of incorrect answers.
- $C$ be the number of unattempted questions.

From the problem statement, we have two primary equations based on the constraints:
1. Total questions: 
   $$A + B + C = N$$
2. Total score: 
   $$3A - B = X$$

To maximize our chances of reaching the target score $X$ efficiently without wasting questions, we want to minimize the number of incorrect answers $B$. Since each correct answer gives $+3$ points and each incorrect answer subtracts $1$ point, we can greedily assume the minimum number of correct answers required to cover score $X$ is $\lceil X / 3 \rceil$.

Let's define $A$ as:
$$A = \lceil X / 3 \rceil = \lfloor (X + 2) / 3 \rfloor$$
*(In the implemented code, integer division with a remainder check is used: `a = x / 3; if (x % 3 != 0) a++;`)*

Once $A$ is fixed:
- The score obtained from these $A$ correct answers is $3A$.
- The excess score that needs to be subtracted using incorrect answers is $B = 3A - X$.
- The remaining questions will be unattempted: $C = N - (A + B)$.

Finally, we validate if the derived values form a valid configuration:
- Total questions must not exceed $N$ (i.e., $A + B \le N$).
- The counts cannot be negative ($A \ge 0$, $B \ge 0$, and $C \ge 0$).

If all conditions are met, we output `YES` along with $A$, $B$, and $C$. Otherwise, we output `NO`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case, as the solution uses basic arithmetic operations and conditional checks. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity**: $\mathcal{O}(1)$ since only a few variables are used to store the input and calculated values.

---

## Solution Code

```cpp
#include <iostream>

using namespace std;

void solve() {
    long long n, x;
    cin >> n >> x;

    long long a = x / 3;
    long long rem = x % 3;
    if (rem != 0) {
        a++;
    }

    long long score_from_a = a * 3;
    long long b = score_from_a - x;
    long long c = n - (a + b);

    if (a + b <= n && c >= 0 && a >= 0 && b >= 0) {
        cout << "YES\n";
        cout << a << " " << b << " " << c << "\n";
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
```