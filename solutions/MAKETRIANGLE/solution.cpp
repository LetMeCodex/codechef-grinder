#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long X, Y, Z;
    cin >> X >> Y >> Z;

    long long moves = 0;

    // We can simulate the process or find the minimum required increments.
    // Since X, Y, Z are very small (<= 10), we can just loop until the triangle condition holds,
    // or we can calculate directly. Given the small constraints (10), a simple loop or check works,
    // but let's be robust.
    // Actually, since T <= 100 and X, Y, Z <= 10, we can just use a loop incrementing the smallest 
    // or we can check all possibilities, or just simulate greedily.
    // Wait, let's look at the conditions:
    // X + Y > Z
    // Y + Z > X
    // X + Z > Y
    
    // Since we only increment, let's sort them such that X <= Y <= Z.
    // Then we only need X + Y > Z. If X + Y <= Z, we need to increase X or Y (or Z, but increasing Z makes it worse).
    // Specifically, we need X + Y > Z. If not, we need Z - (X + Y) + 1 increments.
    // Wait, is it always optimal to just increase the smaller ones? 
    // Yes, to satisfy X + Y > Z when X + Y <= Z, we can increase X (or Y) by `Z - (X + Y) + 1`.
    // Let's check if sorting and checking `X + Y <= Z` is sufficient.
    
    long long arr[3] = {X, Y, Z};
    sort(arr, arr + 3);
    
    if (arr[0] + arr[1] <= arr[2]) {
        moves = arr[2] - (arr[0] + arr[1]) + 1;
    } else {
        moves = 0;
    }
    
    cout << moves << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}