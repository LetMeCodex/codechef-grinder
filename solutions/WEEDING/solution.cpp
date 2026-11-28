#include <iostream>
#include <vector>
#include <algorithm> // Not strictly needed for this solution, but good practice for competitive programming

void solve() {
    long long N_ll, M, K; // N can be int, but M, K and A_i can be large, so use long long
    std::cin >> N_ll >> M >> K;
    int N = static_cast<int>(N_ll); // N fits in int, but problem statement uses N for count

    long long last_weed_appearance_day;
    // Read all A_i values, but we only need the last one (A_N)
    for (int i = 0; i < N; ++i) {
        long long current_A;
        std::cin >> current_A;
        if (i == N - 1) { // If this is the last weed
            last_weed_appearance_day = current_A;
        }
    }

    // Calculate the earliest day the last weed (A_N) can be killed.
    // It appears on last_weed_appearance_day.
    // It needs K sprays.
    // If sprayed on consecutive days starting from its appearance,
    // its K-th spray will be on day: last_weed_appearance_day + K - 1.
    long long earliest_kill_day_for_last_weed = last_weed_appearance_day + K - 1;

    // If this earliest kill day is on or before M, then it's possible to kill the last weed.
    // Since all other weeds appear earlier (A_i < A_N), they will also have enough time.
    // The problem's "at most once per day" constraint is interpreted such that it does not
    // globally limit the total number of sprays across all weeds, but rather limits
    // how many times a single weed can be sprayed on a given day (which is 1).
    // This interpretation is necessary to match the provided sample cases.
    if (earliest_kill_day_for_last_weed <= M) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

int main() {
    // Fast I/O
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}