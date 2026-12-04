# [Whats in the Name (NITIKA)](https://www.codechef.com/problems/NITIKA)

- **Difficulty Rating**: 1299
- **Solved in**: 2 attempt(s)

---

## Problem Summary
The problem requires us to format a person's name according to a specific set of rules:
1. Names can consist of 1, 2, or 3 parts (First Name, Middle Name, Last Name).
2. The **last name** must be fully spelled out with the first letter capitalized and the remaining letters in lowercase.
3. All preceding parts (First and/or Middle names) must be represented by their **initials only** (capitalized), followed by a period (`.`).
4. Proper spacing must be maintained between the name components.

---

## Intuition & Mathematical Observation
- **Parsing**: Since the number of name parts can vary (1 to 3), we can read the entire line of input and use a string stream to split it into individual words.
- **Formatting Rule**: 
  - For any part that is **not** the last one, we only need the first letter, converted to uppercase, followed by a `.` (e.g., `Mohandas` $\rightarrow$ `M.`).
  - For the **last part**, the first letter is capitalized, and all subsequent letters are converted to lowercase (e.g., `KARMANDCHAND` $\rightarrow$ `Karmandchand`).
- **Edge cases**: Input lines might contain trailing carriage returns (`\r`) depending on the environment, which should be safely handled when using `getline`. We also need to properly consume the newline character after reading the test case count `t`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(L)$ per test case, where $L$ is the length of the name string. We iterate through the string to split words and format characters, which takes linear time relative to the size of the input string.
- **Space Complexity**: $\mathcal{O}(L)$ to store the name parts in a vector and the formatted strings.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

string formatNamePart(const string& s, bool isLast) {
    if (s.empty()) return "";
    string res = "";
    res += toupper(s[0]);
    for (size_t i = 1; i < s.length(); ++i) {
        res += tolower(s[i]);
    }
    if (!isLast) {
        return string(1, res[0]) + ".";
    }
    return res;
}

void solve() {
    string line;
    getline(cin, line);
    
    // Handle potential carriage return '\r' for cross-platform safety
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    
    stringstream ss(line);
    vector<string> parts;
    string part;
    while (ss >> part) {
        parts.push_back(part);
    }
    
    int n = parts.size();
    for (int i = 0; i < n; ++i) {
        if (i == n - 1) {
            cout << formatNamePart(parts[i], true);
        } else {
            cout << formatNamePart(parts[i], false) << " ";
        }
    }
    cout << "\n";
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        cin.ignore(); // Properly consume the newline character after reading t
        while (t--) {
            solve();
        }
    }
    return 0;
}
```