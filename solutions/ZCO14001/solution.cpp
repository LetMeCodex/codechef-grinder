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