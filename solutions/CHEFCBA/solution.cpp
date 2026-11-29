#include <bits/stdc++.h>

using namespace std;

bool check_proportion(long long x, long long y, long long z, long long w) {
    if (y == 0 || w == 0) {
        return false; // Ratios involving division by zero are undefined.
    }
    return x * w == y * z;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long a, b, c, d;
    cin >> a >> b >> c >> d;

    vector<long long> nums = {a, b, c, d};
    sort(nums.begin(), nums.end());

    bool possible = false;

    // There are 4! = 24 permutations of the four numbers.
    // We can iterate through all permutations and check if any form a proportion.
    // A proportion is of the form x : y = z : w, which is equivalent to x*w = y*z.
    // We need to check all possible pairings for x, y, z, w.
    // The possible arrangements for (x, y, z, w) from {a, b, c, d} are:
    // 1. (a, b, c, d) -> a:b = c:d
    // 2. (a, b, d, c) -> a:b = d:c
    // 3. (a, c, b, d) -> a:c = b:d
    // 4. (a, c, d, b) -> a:c = d:b
    // 5. (a, d, b, c) -> a:d = b:c
    // 6. (a, d, c, b) -> a:d = c:b
    // And so on for all permutations.

    // A more systematic way is to fix the first two numbers (x, y) and then check the remaining two (z, w).
    // The remaining two numbers can be arranged in two ways: (z, w) or (w, z).
    // So, for each pair (x, y), we check if the remaining two numbers form a proportion.

    do {
        if (check_proportion(nums[0], nums[1], nums[2], nums[3])) {
            possible = true;
            break;
        }
        if (check_proportion(nums[0], nums[1], nums[3], nums[2])) {
            possible = true;
            break;
        }
        if (check_proportion(nums[0], nums[2], nums[1], nums[3])) {
            possible = true;
            break;
        }
        if (check_proportion(nums[0], nums[2], nums[3], nums[1])) {
            possible = true;
            break;
        }
        if (check_proportion(nums[0], nums[3], nums[1], nums[2])) {
            possible = true;
            break;
        }
        if (check_proportion(nums[0], nums[3], nums[2], nums[1])) {
            possible = true;
            break;
        }
    } while (next_permutation(nums.begin(), nums.end()));

    if (possible) {
        cout << "Possible\n";
    } else {
        cout << "Impossible\n";
    }

    return 0;
}