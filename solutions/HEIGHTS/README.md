# [Similar Heights (HEIGHTS)](https://www.codechef.com/problems/HEIGHTS)

- **Difficulty Rating**: 1390
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given the heights of $n$ students. Chef can increase the height of any student to any value he likes. Two students are considered to have "similar heights" if their heights are distinct. However, a student is considered "sad" if there is **no other student** with the exact same height (i.e., their frequency in the array is $1$). 

Our goal is to find the minimum number of height-increase operations required so that **no student is sad** (every height must appear at least twice).

---

## Intuition & Mathematical Observation

1. **Frequency Counting**: First, we count the frequency of each height using a frequency map.
2. **Single Elements (`single_count`)**: We count how many heights appear exactly once. If `single_count == 0`, all heights already appear at least twice, so the answer is `0`.
3. **Handling Multiple Singles (`single_count > 1`)**:
   - If there are multiple heights with a frequency of $1$, we can pair them up by increasing their heights to the maximum height present in the array (`mx`). 
   - Specifically, we can group them together by shifting elements into the maximum element or just adjusting them. The minimum number of operations required for `single_count > 1` turns out to be $\lfloor \frac{\text{single\_count} + 1}{2} \rfloor$.
4. **Handling a Single Unique Element (`single_count == 1`)**:
   - Let the unique single height be $s$, and the maximum height be $mx$.
   - **Case A ($s < mx$)**: We can simply increase the height of the student with height $s$ to $mx$ (or slightly above, but effectively merging/pairing). This takes **$1$ operation**.
   - **Case B ($s == mx$)**: The unique single element is already the maximum element. We cannot increase its height to anything larger to pair it up directly. Instead, we must take an element from another group and increase its height to $mx + 1$:
     - If there is any element with frequency $> 2$, we can borrow one of its instances and move it to $mx + 1$ in **$1$ operation**.
     - If all other elements have a frequency of exactly $2$, borrowing one will leave behind a new single element of frequency $1$. Thus, we need an extra operation to fix the newly created single element, taking **$2$ operations**.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(n \log n)$ or $\mathcal{O}(n)$ per test case, depending on the map implementation. Since we insert elements into a `std::map`, it takes $\mathcal{O}(n \log n)$ time. Iterating over the map takes $\mathcal{O}(u)$ time, where $u$ is the number of unique elements ($u \le n$). Thus, the overall time complexity is $\mathcal{O}(n \log n)$ per test case.
- **Space Complexity**: $\mathcal{O}(n)$ to store the array and the frequency map.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    map<long long, int> freq;
    long long max_val = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        freq[a[i]]++;
        max_val = max(max_val, a[i]);
    }

    // Count how many elements appear only once
    int single_count = 0;
    for (auto& pair : freq) {
        if (pair.second == 1) {
            single_count++;
        }
    }

    if (single_count == 0) {
        cout << 0 << "\n";
        return;
    }

    // Find maximum element
    long long mx = -1;
    for (auto& p : freq) {
        if (p.first > mx) {
            mx = p.first;
        }
    }

    if (single_count > 1) {
        cout << (single_count + 1) / 2 << "\n";
        return;
    }

    // If single_count == 1:
    // Let the unique single element be `s`.
    long long s = -1;
    for (auto& p : freq) {
        if (p.second == 1) {
            s = p.first;
            break;
        }
    }

    // If this single element is NOT the maximum element, we can move it to the maximum element.
    if (s < mx) {
        cout << 1 << "\n";
        return;
    }

    // If this single element IS the maximum element (i.e., s == mx):
    bool has_greater_than_2 = false;
    for (auto& p : freq) {
        if (p.second > 2) {
            has_greater_than_2 = true;
            break;
        }
    }

    if (has_greater_than_2) {
        cout << 1 << "\n";
    } else {
        // If all other elements have frequency exactly 2, taking one creates a new single element.
        // Thus we need 2 operations.
        cout << 2 << "\n";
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