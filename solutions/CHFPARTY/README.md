# [Chef and Party (CHFPARTY)](https://www.codechef.com/problems/CHFPARTY)
- **Difficulty Rating**: 1223
- **Solved in**: 2 attempt(s)

## Problem Summary
Chef wants to organize a party. He has $N$ friends, and for each friend $i$, there's a condition $A_i$. Friend $i$ will only join the party if at least $A_i$ friends are already present. Chef wants to invite friends one by one and wants to maximize the number of friends who eventually join the party.

## Intuition & Mathematical Observation

The core of this problem lies in deciding the optimal order in which to invite friends. Since each friend has a minimum requirement for the number of people already present, it's intuitive to prioritize inviting friends who have lower requirements first. This is a classic greedy approach.

Let's consider why a greedy strategy works. Suppose we have sorted the friends' requirements in non-decreasing order: $A_1 \le A_2 \le \dots \le A_N$. If we invite friends in this order, and a friend $i$ can join (meaning the current number of people present is $\ge A_i$), they will join. If they cannot join (current number of people present $< A_i$), they will leave, and we move on to the next friend.

Consider two friends, $i$ and $j$, with requirements $A_i$ and $A_j$ respectively. If $A_i < A_j$, inviting friend $i$ first is generally more beneficial. If friend $i$ can join, they increase the party size, potentially allowing friend $j$ (and others with higher requirements) to join later. If friend $j$ were invited first and couldn't join, they would leave, and the party size wouldn't increase. If friend $j$ could join, inviting friend $i$ first would still allow friend $i$ to join (since $A_i \le A_j$), and then friend $j$ could also join if the condition is met.

This greedy strategy can be formally proven. Assume there exists an optimal solution where friends are not invited in non-decreasing order of their requirements. Let this optimal solution have a sequence of invited friends $F_1, F_2, \dots, F_k$. If there are two adjacent friends in this sequence, say $F_p$ and $F_{p+1}$, such that $A_{F_p} > A_{F_{p+1}}$, we can swap their positions. If $F_{p+1}$ can join at step $p$, then $F_p$ can also join at step $p$ (since $A_{F_p} \le A_{F_{p+1}}$ is false, meaning $A_{F_p} > A_{F_{p+1}}$). If $F_{p+1}$ cannot join at step $p$, then swapping them won't decrease the total number of friends who join. By repeatedly applying such swaps, we can transform any optimal solution into one where friends are invited in non-decreasing order of their requirements without reducing the number of friends who join.

Therefore, the strategy is:
1. Sort the requirements $A_i$ in non-decreasing order.
2. Iterate through the sorted requirements. Maintain a count of friends currently in the party.
3. For each friend, if the current party size is greater than or equal to their requirement, they join, and we increment the party size.
4. If the current party size is less than their requirement, they cannot join, and we move to the next friend.

The final count of friends in the party will be the maximum possible.

## Complexity Analysis
- **Time Complexity**: $O(N \log N)$
    - Reading the input takes $O(N)$ time.
    - Sorting the vector of requirements takes $O(N \log N)$ time.
    - Iterating through the sorted vector to determine the party size takes $O(N)$ time.
    - Therefore, the dominant factor is sorting, resulting in $O(N \log N)$.

- **Space Complexity**: $O(N)$
    - We use a vector `A` of size $N$ to store the requirements.
    - Other variables use constant space.
    - Thus, the space complexity is $O(N)$.

## Solution Code

```cpp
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
```