# [Longest Common Pattern (LCPESY)](https://www.codechef.com/problems/LCPESY)

- **Difficulty Rating**: 1284
- **Solved in**: 1 attempt(s)

## Problem Summary
Given two strings, `A` and `B`, consisting of alphanumeric characters (lowercase English letters, uppercase English letters, and digits), we need to find the length of the longest string that can be formed as a common pattern. In the context of this problem, the "longest common pattern" refers to the maximum number of characters that can be matched between the two strings, considering the frequency of each character. Order does not matter, and each occurrence of a character in string `A` can be paired with at most one identical character in string `B`.

## Intuition & Mathematical Observation
To find the maximum number of common characters between two strings:
1. We need to count the occurrences of each character in both string `A` and string `B`.
2. For any specific character (e.g., `'a'`, `'Z'`, `'5'`), the number of times it can be part of the common pattern is limited by the minimum of its frequency in string `A` and its frequency in string `B`. That is, $\min(\text{count}_A(c), \text{count}_B(c))$.
3. Summing this minimum frequency across all possible alphanumeric characters gives the total length of the longest common pattern.

Since the character set includes lowercase letters (`'a'` to `'z'`), uppercase letters (`'A'` to `'Z'`), and digits (`'0'` to `'9'`), we can easily map them using their ASCII values. An array of size 128 is sufficient to cover all standard ASCII characters.

## Complexity Analysis

- **Time Complexity**: $O(|A| + |B| + \Sigma)$ per test case, where $|A|$ and $|B|$ are the lengths of the strings and $\Sigma = 128$ is the size of the character set. Since counting characters takes linear time and summing frequencies takes constant time ($128$ operations), the solution is extremely efficient and well within the time limit.
- **Space Complexity**: $O(\Sigma)$ where $\Sigma = 128$ for the frequency arrays, which uses constant extra space.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    string A, B;
    cin >> A >> B;
    
    // Frequency array for characters: 'a'-'z', 'A'-'Z', '0'-'9'
    // Total possible characters: 62 (26 lowercase + 26 uppercase + 10 digits)
    // We can map all characters using their ASCII values.
    // ASCII range: '0' (48) to 'z' (122). Size 128 is more than enough.
    int countA[128] = {0};
    int countB[128] = {0};
    
    for (char c : A) {
        countA[(int)c]++;
    }
    
    for (char c : B) {
        countB[(int)c]++;
    }
    
    long long common_length = 0;
    for (int i = 0; i < 128; i++) {
        common_length += min(countA[i], countB[i]);
    }
    
    cout << common_length << "\n";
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