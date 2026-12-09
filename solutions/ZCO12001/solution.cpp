#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    int max_depth = 0;
    int max_depth_pos = 0;
    
    int max_len = 0;
    int max_len_pos = 0;

    int current_depth = 0;
    
    // Using a vector to store the start positions for each depth level.
    // Since depth cannot exceed n, size n + 1 is sufficient.
    vector<int> depth_start(n + 1, 0); 
    // Also track the start position of the current top-level sequence for maximum length.
    // A sequence of matched brackets starts when depth goes from 0 to 1.
    int current_seq_start = 0;

    for (int i = 0; i < n; ++i) {
        int token;
        cin >> token;
        int pos = i + 1; // 1-based position

        if (token == 1) {
            current_depth++;
            depth_start[current_depth] = pos;
            
            if (current_depth == 1) {
                current_seq_start = pos;
            }

            if (current_depth > max_depth) {
                max_depth = current_depth;
                max_depth_pos = pos;
            }
        } else {
            // closing bracket
            int start_pos = depth_start[current_depth];
            int length = pos - start_pos + 1;
            
            // Wait, the question asks for: "maximum number of symbols between any pair of matched brackets, 
            // including both the outer brackets" - this means ANY pair of matched brackets, 
            // not just top-level ones! My previous logic using `depth_start[current_depth]` 
            // correctly handles ANY matched pair because every closing bracket matches 
            // with the opening bracket that was recorded at `depth_start[current_depth]`.
            
            if (length > max_len) {
                max_len = length;
                max_len_pos = start_pos;
            }
            
            current_depth--;
        }
    }

    cout << max_depth << " " << max_depth_pos << " " << max_len << " " << max_len_pos << "\n";

    return 0;
}