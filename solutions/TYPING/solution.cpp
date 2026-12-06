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
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}