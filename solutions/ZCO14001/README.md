# [Video Game (ZCO14001)](https://www.codechef.com/problems/ZCO14001)
- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to simulate a simple video game involving a crane and stacks of boxes. We are given `N`, the number of stacks, and `H`, the maximum height any stack can reach. Initially, each of the `N` stacks has a certain number of boxes.

The crane starts at the leftmost stack (index 0) and can perform four types of actions:
1.  **Move Left (Command 1)**: Move one position to the left, if not already at the leftmost stack.
2.  **Move Right (Command 2)**: Move one position to the right, if not already at the rightmost stack.
3.  **Pick Up Box (Command 3)**: Pick up a box from the current stack. This is only possible if the crane is not already holding a box AND the current stack has at least one box. If successful, the crane now holds a box, and the stack's height decreases by one.
4.  **Drop Box (Command 4)**: Drop a box onto the current stack. This is only possible if the crane is holding a box AND the current stack is not yet at its maximum height `H`. If successful, the crane no longer holds a box, and the stack's height increases by one.

The simulation continues by reading commands until a `0` (Quit) command is encountered. After all commands are processed, we need to print the final number of boxes in each stack, separated by spaces.

## Intuition & Mathematical Observation

This problem is a straightforward simulation task. There are no complex algorithms or deep mathematical observations required. The core idea is to maintain the state of the game (crane's position, whether it holds a box, and the height of each stack) and update this state according to the given commands.

Here's a breakdown of the intuitive approach:

1.  **Representing Stacks**: A `std::vector<int>` is an ideal data structure to store the number of boxes in each of the `N` stacks. The index of the vector can directly correspond to the stack's position.
2.  **Crane State**:
    *   `current_pos`: An integer variable to track the crane's 0-indexed position. It starts at 0.
    *   `has_box`: A boolean variable to indicate if the crane is currently holding a box. It starts as `false`.
3.  **Command Processing**: A `while` loop can read commands until `0` is encountered. Inside the loop, a `switch` statement is perfect for handling the different command types (1, 2, 3, 4).
4.  **Handling Edge Cases for Movement**:
    *   Moving left: The crane's position cannot go below 0. We can use `current_pos = max(0, current_pos - 1);`
    *   Moving right: The crane's position cannot exceed `N-1`. We can use `current_pos = min(N - 1, current_pos + 1);`
5.  **Handling Edge Cases for Pick/Drop**:
    *   **Pick Up (Command 3)**:
        *   Condition 1: `!has_box` (crane must be empty).
        *   Condition 2: `stacks[current_pos] > 0` (current stack must have boxes).
        *   If both are true, update `has_box = true` and `stacks[current_pos]--`.
    *   **Drop Box (Command 4)**:
        *   Condition 1: `has_box` (crane must be holding a box).
        *   Condition 2: `stacks[current_pos] < H` (current stack must not be at max height).
        *   If both are true, update `has_box = false` and `stacks[current_pos]++`.
6.  **Input/Output Optimization**: For competitive programming, it's good practice to use `ios_base::sync_with_stdio(false); cin.tie(NULL);` to speed up C++ standard I/O operations.
7.  **Final Output**: After the loop terminates, iterate through the `stacks` vector and print its elements, ensuring they are space-separated and a newline character is printed at the end.

## Complexity Analysis

*   **Time Complexity**:
    *   Reading `N` and `H`: $O(1)$.
    *   Reading the initial `N` stack heights: $O(N)$.
    *   Processing commands: Each command (move, pick, drop) involves constant-time operations (array access, simple arithmetic, boolean updates). If there are `M` commands, this phase takes $O(M)$ time. The problem states "The number of commands will be large", implying `M` can be significant.
    *   Printing the final `N` stack heights: $O(N)$.
    *   **Total Time Complexity**: $O(N + M)$. Given `N` up to $10^5$ and `M` potentially up to $10^6$ (or similar magnitude), this linear time complexity is efficient enough.

*   **Space Complexity**:
    *   `stacks` vector: Stores `N` integers, requiring $O(N)$ space.
    *   Other variables (`N`, `H`, `current_pos`, `has_box`, `command`): These take $O(1)$ constant space.
    *   **Total Space Complexity**: $O(N)$. For `N = 10^5`, a vector of integers would consume approximately $10^5 \times 4$ bytes = 400 KB, which is well within typical memory limits (e.g., 256 MB).

## Solution Code

```cpp
#include <iostream> // Required for standard input/output operations (cin, cout)
#include <vector>   // Required for std::vector to store stack heights
#include <algorithm> // Required for std::max and std::min functions

// As per problem instructions, use `using namespace std;`
using namespace std;

int main() {
    // Optimize C++ standard streams for competitive programming.
    // `ios_base::sync_with_stdio(false)` unties C++ streams from C standard streams.
    // `cin.tie(NULL)` prevents `cout` from flushing before `cin` reads input.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N; // The width of the game (number of stacks of boxes)
    long long H; // The maximum height of each stack. Using long long for H, though int would suffice for 10^8.

    // Read N and H from the first line of input
    cin >> N >> H;

    // Create a vector to store the number of boxes in each stack.
    // The size is N, and initial values will be read from input.
    vector<int> stacks(N);
    for (int i = 0; i < N; ++i) {
        cin >> stacks[i]; // Read initial number of boxes for each stack
    }

    int current_pos = 0; // The crane's current position, 0-indexed (starts at the leftmost stack)
    bool has_box = false; // Flag to indicate if the crane is currently holding a box (starts with no box)

    int command;
    // Read commands until the 'Quit' command (0) is encountered
    while (cin >> command && command != 0) {
        switch (command) {
            case 1: // Command 1: Move one position left
                // The crane cannot move past the leftmost position (index 0)
                current_pos = max(0, current_pos - 1);
                break;
            case 2: // Command 2: Move one position right
                // The crane cannot move past the rightmost position (index N-1)
                current_pos = min(N - 1, current_pos + 1);
                break;
            case 3: // Command 3: Pick up a box from the current stack
                // A box can only be picked up if the crane is not already holding one
                // AND the current stack has at least one box.
                if (!has_box && stacks[current_pos] > 0) {
                    has_box = true;          // Crane now holds a box
                    stacks[current_pos]--;   // One box is removed from the stack
                }
                break;
            case 4: // Command 4: Drop a box on the current stack
                // A box can only be dropped if the crane is holding one
                // AND the current stack is not yet at its maximum height H.
                // If stacks[current_pos] == H, dropping would make it H+1, which is ignored.
                if (has_box && stacks[current_pos] < H) {
                    has_box = false;         // Crane no longer holds a box
                    stacks[current_pos]++;   // One box is added to the stack
                }
                break;
            // Default case for any unexpected command values (though problem implies only 0-4)
            default:
                break;
        }
    }

    // After all commands are processed, print the final state of the stacks.
    // Numbers should be space-separated, with no trailing space after the last number.
    for (int i = 0; i < N; ++i) {
        cout << stacks[i] << (i == N - 1 ? "" : " ");
    }
    cout << "\n"; // Print a newline character at the end

    return 0; // Indicate successful execution
}
```