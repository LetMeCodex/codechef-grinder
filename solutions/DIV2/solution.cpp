#include <bits/stdc++.h>
using namespace std;

// Function to find the minimum operations to make all elements equal to 'target'
// If it's impossible to reach 'target' from A[i], return -1.
long long get_ops(long long A_i, long long target) {
    if (A_i < target) return -1;
    long long ops = 0;
    while (A_i > target) {
        A_i /= 2;
        ops++;
    }
    if (A_i == target) return ops;
    return -1;
}

void solve() {
    int N;
    cin >> N;
    vector<long long> A(N);
    long long min_val = -1;
    
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        if (min_val == -1 || A[i] < min_val) {
            min_val = A[i];
        }
    }

    long long min_total_ops = -1;

    // The target value must be reachable by all elements.
    // Therefore, the target value must be present as a prefix/ancestor in the division chain
    // of the minimum element in the initial array (since any element can only decrease).
    // Actually, any number can be reduced to any of its ancestors in the binary division tree.
    // The minimum element in the original array can only go down. Wait, any element can be reduced.
    // The optimal target must be one of the values that the minimum element can take,
    // because if we target something smaller than the minimum element, the minimum element can't reach it.
    // Wait, the minimum element can be reduced further. So the target could be anything <= min(A).
    // Specifically, any element in A can be reduced to 0, 1, 2, ..., up to itself.
    // But since we want to minimize operations, the target value should ideally be among the 
    // reachable values of ALL elements. 
    // Since we can try all possible values that the minimum element can reach (from min_val down to 0),
    // let's collect all numbers formed by dividing min_val by 2 repeatedly until 0 (or just include 0 if needed, though 0 is always reachable).
    // Actually, the target *must* be an integer that can be reached from all elements.
    // Since $A_i \le 10^9$, the number of division steps for any element is at log2(10^9) ≈ 30.
    // We can collect all possible targets by taking the division chain of the minimum element in A.
    
    vector<long long> possible_targets;
    long long temp = min_val;
    while (temp >= 0) {
        possible_targets.push_back(temp);
        if (temp == 0) break;
        temp /= 2;
    }
    // Also include 0 just in case
    if (find(possible_targets.begin(), possible_targets.end(), 0) == possible_targets.end()) {
        possible_targets.push_back(0);
    }

    for (long long target : possible_targets) {
        long long current_ops = 0;
        bool possible = true;
        for (int i = 0; i < N; i++) {
            long long ops = get_ops(A[i], target);
            if (ops == -1) {
                possible = false;
                break;
            }
            current_ops += ops;
        }

        if (possible) {
            if (min_total_ops == -1 || current_ops < min_total_ops) {
                min_total_ops = current_ops;
            }
        }
    }

    cout << min_total_ops << "\n";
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