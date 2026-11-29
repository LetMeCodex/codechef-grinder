#include <bits/stdc++.h> // Includes iostream, vector, algorithm, etc.

// Using namespace std; is requested by the problem statement.
using namespace std;

void solve() {
    int N;
    cin >> N; // Read the number of friends.
    vector<int> A(N); // Create a vector to store the conditions A_i.
    for (int i = 0; i < N; ++i) {
        cin >> A[i]; // Read each friend's condition.
    }

    // Sort the conditions A_i in non-decreasing order.
    // This is the core of the greedy strategy:
    // prioritize friends who require fewer people to be present.
    // This ensures we find an optimal arrival order.
    sort(A.begin(), A.end());

    int current_party_size = 0; // Counter for friends who have successfully joined.
                                // Initially, no one has joined.

    // Iterate through the friends in the order of their sorted requirements.
    // This simulates an optimal arrival order.
    for (int i = 0; i < N; ++i) {
        // Check if the current friend's condition (A[i]) is met.
        // A friend joins if the number of people already at the party
        // is greater than or equal to their requirement.
        // The condition is: if (people_present < A[i]) leave, else join.
        // This is equivalent to: if (people_present >= A[i]) join.
        if (current_party_size >= A[i]) {
            current_party_size++; // This friend joins, so increment the party size.
        }
        // If current_party_size < A[i], this friend cannot join.
        // They leave, and current_party_size remains unchanged.
        // We then move to the next friend in the sorted list.
    }

    // The final current_party_size is the maximum number of friends who could join.
    cout << current_party_size << "\n";
}

int main() {
    // Fast I/O setup as requested for competitive programming.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T; // Read the number of test cases.
    while (T--) { // Loop through each test case.
        solve(); // Call the solve function for each test case.
    }

    return 0;
}