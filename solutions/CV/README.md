# [CV (CV)](https://www.codechef.com/problems/CV)
- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given a string $S$ of length $N$ consisting of lowercase English alphabets. We need to count the number of "consonant-vowel" pairs that appear consecutively in the string. More formally, we need to find the number of indices $i$ (where $0 \le i < N-1$) such that the character at index $i$ is a consonant and the character at index $i+1$ is a vowel. The vowels are defined as `'a'`, `'e'`, `'i'`, `'o'`, and `'u'`, while all other characters are considered consonants.

## Intuition & Mathematical Observation
To solve this problem efficiently, we can inspect every adjacent pair of characters in the string $S$. 
1. We define a helper function `isVowel(char c)` to check if a given character is one of the five standard vowels.
2. We then iterate through the string from index $i = 0$ to $N - 2$.
3. For each index $i$, we check the condition: `!isVowel(s[i]) && isVowel(s[i + 1])`. 
4. If the condition evaluates to true, it means the current character is a consonant followed immediately by a vowel. We increment our counter.
5. Finally, after checking all adjacent pairs, we print the total count.

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the string. We iterate through the string of length $N$ a single time, and the vowel check takes $\mathcal{O}(1)$ time.
- **Space Complexity**: $\mathcal{O}(N)$ to store the string $S$ of length $N$ (or $\mathcal{O}(1)$ auxiliary space if we exclude the input storage).

## Solution Code
```cpp
#include <bits/stdc++.h>
using namespace std;

bool isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int count = 0;
    for (int i = 0; i < n - 1; i++) {
        if (!isVowel(s[i]) && isVowel(s[i + 1])) {
            count++;
        }
    }
    cout << count << "\n";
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