#include <bits/stdc++.h> // Includes iostream, vector, string, etc.

// Using namespace std; as requested by the prompt.
using namespace std;

int main() {
    // Fast I/O as requested by the prompt.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int K, N;
    cin >> K >> N;

    // Store the K favorite lucky strings.
    // The maximum length of each string is 50, and K is up to 50.
    // Total memory for favorite_strings: 50 * 50 characters = 2500 characters.
    vector<string> favorite_strings(K);
    for (int i = 0; i < K; ++i) {
        cin >> favorite_strings[i];
    }

    // Process each of the N found lucky strings.
    // N is up to 50.
    for (int i = 0; i < N; ++i) {
        string current_B_string;
        cin >> current_B_string;

        bool is_good = false;

        // Condition 1: Check if the length of the string is 47 or more.
        // String length access is O(1).
        if (current_B_string.length() >= 47) {
            is_good = true;
        } else {
            // Condition 2: If length is less than 47, check if any favorite string is a substring.
            // Iterate through all K favorite strings.
            for (int j = 0; j < K; ++j) {
                // string::find returns string::npos if the substring is not found.
                // In the worst case, string::find takes O(|current_B_string| * |favorite_strings[j]|) time.
                // Max |current_B_string| is 46 (since >=47 is handled), max |favorite_strings[j]| is 50.
                // So, one find operation is roughly 46 * 50 = 2300 operations.
                // K such operations: 50 * 2300 = 115,000 operations for one B_i.
                if (current_B_string.find(favorite_strings[j]) != string::npos) {
                    is_good = true;
                    break; // Found a favorite string as a substring, no need to check further for this B_i.
                }
            }
        }

        // Print the result for the current string.
        if (is_good) {
            cout << "Good\n";
        } else {
            cout << "Bad\n";
        }
    }

    return 0;
}