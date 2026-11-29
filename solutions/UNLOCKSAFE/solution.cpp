#include <cstdio>    // For scanf, printf
#include <vector>
#include <algorithm> // For std::min
#include <cstdlib>   // For std::abs

void solve() {
    int N;
    long long K;
    // Use scanf for faster input
    scanf("%d %lld", &N, &K);

    std::vector<int> A(N);
    std::vector<int> B(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &A[i]);
    }
    for (int i = 0; i < N; ++i) {
        scanf("%d", &B[i]);
    }

    long long total_min_moves = 0;
    int max_min_moves_val = 0; // Max s_i value, used for calculating min parity flip cost

    for (int i = 0; i < N; ++i) {
        int diff = std::abs(A[i] - B[i]);
        int min_moves_i = std::min(diff, 9 - diff); // s_i
        total_min_moves += min_moves_i;
        if (min_moves_i > max_min_moves_val) {
            max_min_moves_val = min_moves_i;
        }
    }

    // Condition 1: K must be at least total_min_moves
    if (K < total_min_moves) {
        printf("No\n"); // Use printf for faster output
        return;
    }

    // Calculate the difference between K and the minimum possible moves
    long long diff_K = K - total_min_moves;

    // Condition 2: Parity check
    if (diff_K % 2 == 0) {
        // If diff_K is even, we can always add pairs of (UP, DOWN) moves
        // to any dial to consume the extra moves without changing the final state
        // or the parity of moves on any dial.
        printf("Yes\n");
    } else {
        // If diff_K is odd, we need to change the parity of moves on an odd number of dials.
        // The most efficient way is to change parity on exactly one dial.
        // Changing parity on a dial i means using l_i moves instead of s_i moves.
        // This costs (l_i - s_i) = (9 - s_i) - s_i = 9 - 2*s_i additional moves.
        // This cost is always odd.
        // To minimize the total K, we pick the dial j that minimizes this cost,
        // which means picking the dial with the maximum s_j (max_min_moves_val).
        long long min_cost_to_flip_parity = 9 - 2 * max_min_moves_val;

        // We need K to be at least total_min_moves + min_cost_to_flip_parity
        // (This accounts for using l_j instead of s_j on one dial, and s_i on others).
        // The remaining moves (K - (total_min_moves + min_cost_to_flip_parity))
        // will be even, as (odd - (odd + odd)) = (odd - even) = odd.
        // So the parity of remaining moves is correct. We just need to check if it's non-negative.
        if (K >= total_min_moves + min_cost_to_flip_parity) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }
}

int main() {
    // No need for std::ios_base::sync_with_stdio(false); or std::cin.tie(NULL);
    // when using scanf/printf
    
    int T;
    scanf("%d", &T);
    while (T--) {
        solve();
    }

    return 0;
}