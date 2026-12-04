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