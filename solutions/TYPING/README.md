# [Chef and Typing (TYPING)](https://www.codechef.com/problems/TYPING)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem asks us to calculate the total time taken by Chef to type a given list of $n$ words. 
The typing rules are as follows:
- The keyboard uses two hands: the left hand for characters `'d'` and `'f'`, and the right hand for characters `'j'` and `'k'`.
- Typing the **first character** of any word takes $0.2$ seconds.
- Typing any subsequent character takes:
  - $0.2$ seconds if it is typed with a **different hand** than the previous character.
  - $0.4$ seconds if it is typed with the **same hand** as the previous character.
- If a word appears multiple times in the input list, typing it from the second time onwards takes **half** of the time it took the first time.

To avoid floating-point precision issues, we can scale all time values by a factor of $10$ (i.e., measuring time in tenths of a second: $0.2$ seconds becomes $2$ units, and $0.4$ seconds becomes $4$ units).

---

## Intuition & Mathematical Observation
1. **Hand Alternation**: For each character in a word (starting from the second one), we check if its hand matches the hand of the preceding character using a helper function `isLeft(char c)`.
2. **Memoization / Handling Duplicates**: Since words can repeat, we can store the calculated time for each unique word in a hash map (`std::map` or `std::unordered_map`). 
   - If a word has already been typed before, we simply add half of its original typing time to our `total_time`.
   - If it's a new word, we calculate its full typing time, store it in the map, and add it to the total.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(\sum |S| \log K)$, where $|S|$ is the length of each string and $K$ is the number of unique words processed so far (due to map insertions and lookups). If we consider the maximum constraints, this easily runs well within the time limit.
- **Space Complexity**: $\mathcal{O}(\sum |S|)$ to store the unique words and their corresponding typing times in the map.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

// Function to check which hand is used for a character
// Left hand: 'd', 'f'
// Right hand: 'j', 'k'
bool isLeft(char c) {
    return c == 'd' || c == 'f';
}

void solve() {
    int n;
    cin >> n;
    
    map<string, int> word_time;
    int total_time = 0;
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        if (word_time.count(s)) {
            total_time += word_time[s] / 2;
        } else {
            int current_word_time = 0;
            // First character takes 0.2 seconds = 2 tenths of a second
            current_word_time += 2;
            
            for (size_t j = 1; j < s.length(); j++) {
                // If same hand: 0.4 seconds = 4 tenths
                // If different hand: 0.2 seconds = 2 tenths
                if (isLeft(s[j]) == isLeft(s[j - 1])) {
                    current_word_time += 4;
                } else {
                    current_word_time += 2;
                }
            }
            
            word_time[s] = current_word_time;
            total_time += current_word_time;
        }
    }
    
    cout << total_time << "\n";
}

int main() {
    // Optimize standard I/O operations for performance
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