#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    int ones_in_a = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] == 1) ones_in_a++;
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    // 1. If any element in B is 1 but A[i] is 0, we can only ever change A[j] to 1
    // if there is at least one '1' present in the initial array A.
    // Wait, let's analyze the operation:
    // A_j = A_i | A_j | A_k.
    // This operation can NEVER change a 1 to a 0, it can only change 0 to 1 (if there is a 1 involved).
    // Therefore, if B[i] == 0, then A[i] must be 0. If A[i] == 1 and B[i] == 0, we can NEVER make it 0.
    for (int i = 0; i < n; i++) {
        if (a[i] > b[i]) {
            cout << "NO\n";
            return;
        }
    }

    // 2. If A already has at least one '1', we can propagate that '1' to any position 
    // because N >= 3 allows us to shift 1s left and right using overlapping triples.
    // Specifically, if there is a '1' anywhere in A, we can turn any 0 into 1 if needed.
    // But wait, what if B has a 0 where A has a 0? That's fine.
    // What if B has a 1 where A has a 0? We need at least one '1' in A to propagate.
    // If there is NO '1' in A (ones_in_a == 0), then A is all zeros. 
    // In that case, we can never produce any '1' in A. So if B has any '1', it's impossible.
    if (ones_in_a == 0) {
        for (int i = 0; i < n; i++) {
            if (b[i] == 1) {
                cout << "NO\n";
                return;
            }
        }
        cout << "YES\n";
        return;
    }

    // 3. What if A has at least one '1', but B requires some elements to become 1?
    // Since we have at least one '1' in A, can we make ANY middle element (or endpoint with help) 1?
    // Wait, the endpoints A[0] and A[n-1] cannot be the middle element `j` directly in the operation 
    // because `1 <= i < j < k <= N`. So `j` can range from index 1 to N-2 (0-indexed).
    // Can A[0] or A[N-1] be changed?
    // Let's check if A[0] can be changed if B[0] == 1 and A[0] == 0.
    // If we have a '1' at some index `x`, can we bring it to index 0?
    // Since N >= 3, if we have a '1' at index 1, we can set A[0] = A[0] | A[1] | A[2]? No, 0 cannot be `j` since `1 <= i < j < k`.
    // Wait! Can we change A[0] or A[N-1]? 
    // The operation sets $A_j = A_i | A_j | A_k$ for $1 \le i < j < k \le N$ (1-indexed).
    // In 0-indexed, $0 < j < N-1$. This means $A_0$ and $A_{N-1}$ CANNOT be modified directly by the operation!
    // Therefore, if $A_0 \neq B_0$ or $A_{N-1} \neq B_{N-1}$, we can never change them.
    if (a[0] != b[0] || a[n - 1] != b[n - 1]) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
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