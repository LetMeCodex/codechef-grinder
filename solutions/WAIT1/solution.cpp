#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<long long> a(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> a[i];
        }

        long long total_wait_time = 0;
        long long current_entry_time = 0;

        for (int i = 0; i < n; ++i) {
            // The i-th person (0-indexed) arrives at time a[i].
            // They can enter only after the previous person (i-1) has entered.
            // The earliest they can enter is max(their arrival time, the entry time of the previous person).
            // If their arrival time is earlier than the previous person's entry time, they have to wait.
            // The entry time for the current person is the maximum of their arrival time and the entry time of the person before them.
            
            // For the first person (i=0), their entry time is simply their arrival time.
            if (i == 0) {
                current_entry_time = a[i];
            } else {
                // For subsequent people, they can enter at the maximum of their arrival time
                // and the time the previous person entered.
                // If a[i] < current_entry_time, they have to wait until current_entry_time.
                // The wait time for this person is current_entry_time - a[i].
                if (a[i] < current_entry_time) {
                    total_wait_time += (current_entry_time - a[i]);
                } else {
                    // If they arrive at or after the previous person's entry time,
                    // they don't wait for the previous person, but their entry time
                    // becomes their arrival time.
                    current_entry_time = a[i];
                }
            }
        }
        std::cout << total_wait_time << "\n";
    }
    return 0;
}