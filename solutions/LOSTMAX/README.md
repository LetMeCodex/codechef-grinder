# [Find the Maximum Value (LOSTMAX)](https://www.codechef.com/problems/LOSTMAX)

- **Difficulty Rating**: 1392
- **Solved in**: 1 attempt(s)

---

## Problem Summary
You are given a sequence of numbers on a single line. The sequence has a peculiar property: it consists of $N$ actual numbers along with one extra number which is equal to $N$ itself. However, you do not know which of the numbers is $N$ and which ones are the actual data elements. 

Your task is to find the maximum value among the $N$ actual numbers after removing the single occurrence of the value $N$ from the input sequence.

---

## Intuition & Mathematical Observation
1. **Input Format Handling**: The input provides a variable number of integers on a single line for each test case. Because of varying whitespace and newline behaviors (especially after reading the number of test cases $T$), we need to read an entire line as a `string` and use a `stringstream` to extract all the integers.
2. **Determining $N$**: If the total count of numbers in the input line is $K$, then one of these numbers represents $N$, and the remaining $N$ numbers are the actual values. Therefore, the total count of numbers $K$ is equal to $N + 1$. This implies that $N = K - 1$.
3. **Removing the Marker**: The problem states that the number $N$ is present in the sequence. To isolate the actual numbers, we must remove **one** occurrence of the value equal to $N$ from our collection. 
   - *Edge Case Note*: What if one of the actual data elements also happens to have the exact same value as $N$? The problem guarantees that $N$ is included as part of the sequence specification, so we simply need to drop a single instance of the value $N$. A standard flag-based check (`removed` boolean) ensures we only drop the first occurrence of $x == N$, preserving any other identical numbers that belong to the actual dataset.
4. **Finding the Maximum**: After filtering out the value $N$, we find the maximum element among the remaining numbers.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O(K)}$ per test case, where $K$ is the number of integers in the input line. Parsing the string, iterating through the numbers to remove $N$, and finding the maximum element all take linear time with respect to the input size $K$.
- **Space Complexity**: $\mathcal{O(K)}$ per test case, to store the parsed numbers in vectors (`nums` and `actual_nums`).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    string line;
    getline(cin, line);
    if (line.empty()) {
        getline(cin, line);
    }
    
    stringstream ss(line);
    vector<long long> nums;
    long long val;
    while (ss >> val) {
        nums.push_back(val);
    }
    
    // Total numbers = N + 1, so N = nums.size() - 1
    int n = nums.size() - 1;
    vector<long long> actual_nums;
    bool removed = false;
    
    // Remove exactly one occurrence of the value N
    for (long long x : nums) {
        if (!removed && x == n) {
            removed = true;
        } else {
            actual_nums.push_back(x);
        }
    }
    
    // Find the maximum among the actual numbers
    long long max_val = *max_element(actual_nums.begin(), actual_nums.end());
    cout << max_val << "\n";
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        string dummy;
        getline(cin, dummy); // Consume the leftover newline after reading t
        while (t--) {
            solve();
        }
    }
    return 0;
}
```