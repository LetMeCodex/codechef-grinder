# [Alt-Tab (ALTTAB)](https://www.codechef.com/problems/ALTTAB)
- **Difficulty Rating**: 1396
- **Solved in**: 1 attempt(s)

## Problem Summary
You are given a chronological sequence of $N$ program windows that were opened/switched to. When a user presses `Alt-Tab`, the currently active program moves to the top of the stack, and the others shift down. 

Given the sequence of program names in the order they were accessed, we need to determine the final order of programs on the Alt-Tab window stack from top to bottom. For each unique program, we only need to output the last 2 characters of its name.

## Intuition & Mathematical Observation
1. **Order of Recency**: The input gives us the sequence of programs from the first click to the last click. This means the program that appears *last* in the input is currently at the very top of the Alt-Tab stack. The program appearing *second to last* is right below it, and so on.
2. **Reverse Traversal**: To process the stack from top to bottom (most recently used to least recently used), we should iterate through the given list of programs in **reverse order** (from index $N-1$ down to $0$).
3. **Duplicate Removal**: As we iterate backwards, if we encounter a program name we have already seen, it means it was already brought to a more recent position in the stack earlier (closer to the end of the input). Therefore, we should ignore any subsequent (earlier in the input) occurrences of that program.
4. **Formatting**: For each newly encountered unique program during this reverse traversal, we extract its last 2 characters and append them to our result string.

## Complexity Analysis
- **Time Complexity**: $O(N \times L)$, where $N$ is the number of programs and $L$ is the maximum length of a program's name. We iterate through the list of programs once in reverse, and hash set operations (`insert`, `find`) take $O(L)$ time on average for strings of length $L$. String substring extraction also takes $O(L)$ time. Given constraints typically found in such problems, this easily runs well within the time limit.
- **Space Complexity**: $O(N \times L)$ to store the list of programs and the hash set (`unordered_set`) of seen program names, as well as the resultant string.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<string> programs(n);
    for (int i = 0; i < n; i++) {
        cin >> programs[i];
    }

    unordered_set<string> seen;
    string result = "";

    // Traverse from the most recently opened (end) to the first opened (start)
    for (int i = n - 1; i >= 0; i--) {
        if (seen.find(programs[i]) == seen.end()) {
            seen.insert(programs[i]);
            // Append the last two characters of the program name
            int len = programs[i].length();
            result += programs[i].substr(len - 2, 2);
        }
    }

    cout << result << "\n";

    return 0;
}
```