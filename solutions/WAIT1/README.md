# [Waiting (Easy) (WAIT1)](https://www.codechef.com/problems/WAIT1)
- **Difficulty Rating**: 1103
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem asks us to calculate the total waiting time for a group of $N$ people entering a room. Each person $i$ arrives at time $a_i$. People enter the room one by one. A person can only enter the room if the person before them has already entered. If a person arrives before the person before them has entered, they must wait until the previous person enters. The goal is to find the sum of waiting times for all people.

## Intuition & Mathematical Observation

Let's consider the people in the order they are given, from $i=0$ to $N-1$.
For the first person ($i=0$), they arrive at time $a_0$. Since there is no one before them, they can enter immediately upon arrival. Their entry time is $a_0$. Their waiting time is $0$.

For the second person ($i=1$), they arrive at time $a_1$. They can only enter after the first person has entered. The first person entered at time $a_0$.
So, the second person can enter at the earliest at time $\max(a_1, a_0)$.
If $a_1 \ge a_0$, the second person arrives at or after the first person enters. They don't have to wait for the first person. Their entry time is $a_1$. Their waiting time is $0$.
If $a_1 < a_0$, the second person arrives before the first person enters. They must wait until the first person enters at time $a_0$. Their entry time is $a_0$. Their waiting time is $a_0 - a_1$.

Let's generalize this. Let $E_i$ be the entry time for person $i$, and $W_i$ be the waiting time for person $i$.
For person $i$, they arrive at time $a_i$. They can enter only after person $i-1$ has entered.
The earliest person $i$ can enter is at time $\max(a_i, E_{i-1})$.
So, $E_i = \max(a_i, E_{i-1})$.

The waiting time for person $i$ is the difference between their entry time and their arrival time:
$W_i = E_i - a_i$.
Note that $W_i$ will always be non-negative because $E_i = \max(a_i, E_{i-1}) \ge a_i$.

The total waiting time is the sum of waiting times for all people:
Total Wait Time = $\sum_{i=0}^{N-1} W_i = \sum_{i=0}^{N-1} (E_i - a_i)$.

Let's trace the entry times:
$E_0 = a_0$
$E_1 = \max(a_1, E_0) = \max(a_1, a_0)$
$E_2 = \max(a_2, E_1) = \max(a_2, \max(a_1, a_0))$
...
$E_i = \max(a_i, E_{i-1})$

This means $E_i$ is the maximum of $a_i$ and all previous arrival times $a_0, a_1, \dots, a_{i-1}$.
$E_i = \max(a_i, a_{i-1}, \dots, a_0)$.

So, the waiting time for person $i$ is:
$W_i = \max(a_i, a_{i-1}, \dots, a_0) - a_i$.

The total waiting time is $\sum_{i=0}^{N-1} (\max(a_i, a_{i-1}, \dots, a_0) - a_i)$.

We can compute this iteratively. We maintain the `current_entry_time` which represents $E_{i-1}$ when we are considering person $i$.
For person $i$:
1. Their arrival time is $a_i$.
2. The previous person entered at `current_entry_time` (which is $E_{i-1}$).
3. Person $i$ can enter at $\max(a_i, \text{current\_entry\_time})$. This becomes the new `current_entry_time` for the next iteration ($E_i$).
4. The waiting time for person $i$ is $\max(a_i, \text{current\_entry\_time}) - a_i$.

Let's refine the logic for calculating waiting time directly.
When considering person $i$ arriving at $a_i$, and the previous person entered at `prev_entry_time`:
The earliest person $i$ can enter is `max(a_i, prev_entry_time)`.
If $a_i < \text{prev\_entry\_time}$, then person $i$ has to wait. The waiting time is $\text{prev\_entry\_time} - a_i$. The entry time for person $i$ will be $\text{prev\_entry\_time}$.
If $a_i \ge \text{prev\_entry\_time}$, then person $i$ arrives at or after the previous person entered. They don't wait for the previous person. Their entry time is $a_i$. Their waiting time is $0$. The entry time for person $i$ will be $a_i$.

This can be simplified:
Let `current_entry_time` store the entry time of the person *before* the current one being processed.
Initialize `total_wait_time = 0` and `current_entry_time = 0` (or some value that won't affect the first person's calculation, like $-\infty$, but $0$ works if arrival times are non-negative).

For $i = 0$ to $N-1$:
  Read arrival time $a_i$.
  If $i == 0$:
    `current_entry_time = a_i` (first person enters at their arrival time).
  Else:
    If $a_i < \text{current\_entry\_time}$:
      // Person i arrives before the previous person entered.
      // They wait until current_entry_time.
      `total_wait_time += (current_entry_time - a_i)`
      // Their entry time is current_entry_time.
      // current_entry_time remains the same for the next iteration (as it's the entry time of person i).
    Else ($a_i \ge \text{current\_entry\_time}$):
      // Person i arrives at or after the previous person entered.
      // They don't wait for the previous person.
      // Their entry time is their arrival time a_i.
      `current_entry_time = a_i`
      // Their waiting time is 0.

This logic is exactly what the provided solution code implements. The `current_entry_time` variable correctly tracks the entry time of the person *just processed*, which then becomes the constraint for the *next* person.

Example:
N = 3
a = [2, 5, 3]

i = 0:
  a[0] = 2
  current_entry_time = 2
  total_wait_time = 0

i = 1:
  a[1] = 5
  current_entry_time (from previous person) = 2
  a[1] (5) >= current_entry_time (2)
  No wait for person 1.
  current_entry_time becomes a[1] = 5.
  total_wait_time = 0

i = 2:
  a[2] = 3
  current_entry_time (from previous person) = 5
  a[2] (3) < current_entry_time (5)
  Person 2 waits. Wait time = current_entry_time - a[2] = 5 - 3 = 2.
  total_wait_time += 2. total_wait_time = 2.
  current_entry_time remains 5 (entry time of person 2).

Final total_wait_time = 2.

Let's verify with the formula:
E0 = a0 = 2
E1 = max(a1, E0) = max(5, 2) = 5
E2 = max(a2, E1) = max(3, 5) = 5

W0 = E0 - a0 = 2 - 2 = 0
W1 = E1 - a1 = 5 - 5 = 0
W2 = E2 - a2 = 5 - 3 = 2

Total Wait Time = W0 + W1 + W2 = 0 + 0 + 2 = 2.
The logic holds.

## Complexity Analysis

- **Time Complexity**: $O(N)$
  The code iterates through the $N$ arrival times once. Inside the loop, operations are constant time. Therefore, the total time complexity is linear with respect to the number of people, $N$.

- **Space Complexity**: $O(N)$
  A `std::vector<long long> a(n)` is used to store the arrival times. This vector takes $O(N)$ space. If we were allowed to read arrival times one by one and process them without storing the entire array, the space complexity could be $O(1)$. However, the current implementation uses $O(N)$ space for the input array.

## Solution Code

```cpp
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

int main() {
    // Optimize C++ standard streams for competitive programming
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Number of test cases
    std::cin >> t;
    while (t--) {
        int n; // Number of people
        std::cin >> n;
        std::vector<long long> a(n); // Vector to store arrival times
        for (int i = 0; i < n; ++i) {
            std::cin >> a[i];
        }

        long long total_wait_time = 0;
        // current_entry_time stores the entry time of the person *before* the current one being processed.
        // For the first person, their entry time is simply their arrival time.
        // We can initialize it to 0, and handle the first person as a special case.
        long long current_entry_time = 0; 

        for (int i = 0; i < n; ++i) {
            // The i-th person (0-indexed) arrives at time a[i].
            // They can enter only after the previous person (i-1) has entered.
            // The earliest they can enter is max(their arrival time, the entry time of the previous person).
            
            if (i == 0) {
                // The first person enters at their arrival time.
                current_entry_time = a[i];
            } else {
                // For subsequent people:
                // If their arrival time a[i] is earlier than the time the previous person entered (current_entry_time),
                // they have to wait. The waiting time is the difference between when the previous person entered
                // and when they arrived.
                if (a[i] < current_entry_time) {
                    total_wait_time += (current_entry_time - a[i]);
                    // Their entry time is the same as the previous person's entry time,
                    // so current_entry_time remains unchanged for the next iteration.
                } else {
                    // If they arrive at or after the previous person's entry time,
                    // they don't wait for the previous person. Their entry time becomes their arrival time.
                    current_entry_time = a[i];
                }
            }
        }
        std::cout << total_wait_time << "\n";
    }
    return 0;
}
```