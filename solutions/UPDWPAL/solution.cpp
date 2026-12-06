#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // A palindrome condition: A_i == A_{N-1-i} initially.
    // If we apply the operation with choice X:
    // New value of A_i (let's call it f(A_i, X)):
    // If A_i <= X, A_i' = A_i + 1
    // If A_i > X, A_i' = A_i - 1
    //
    // For a pair (A_i, A_j) where j = N - 1 - i, we need A_i' == A_j'.
    // If A_i == A_j initially, they are already equal, and the operation will apply the 
    // same transformation to both (since A_i <= X iff A_j <= X). So they remain equal.
    // Thus, pairs with A_i == A_j need no special X.
    //
    // If A_i != A_j, we need to find an X such that f(A_i, X) == f(A_j, X).
    // Assume without loss of generality that A_i < A_j.
    // The possible transformations are:
    // Case 1: A_i + 1 == A_j - 1 => A_j - A_i = 2.
    //         This happens if A_i <= X and A_j > X, meaning A_i <= X < A_j.
    //         So X can be any integer in [A_i, A_j - 1]. Such X exists since A_j - A_i = 2.
    // Case 2: A_i + 1 == A_j + 1 => A_i == A_j (not possible since we only look at A_i != A_j).
    // Case 3: A_i - 1 == A_j - 1 => A_i == A_j (not possible).
    // Case 4: A_i - 1 == A_j + 1 => A_i > A_j + 2 (contradiction, A_i < A_j).
    //
    // Wait, let's re-evaluate:
    // We need f(A_i, X) == f(A_j, X).
    // Since A_i != A_j, let's say A_i < A_j.
    // Possible outcomes for (A_i', A_j'):
    // 1. A_i + 1 == A_j - 1  =>  A_j - A_i = 2, and we need A_i <= X < A_j.
    // 2. A_i + 1 == A_j + 1  =>  A_i == A_j (False).
    // 3. A_i - 1 == A_j - 1  =>  A_i == A_j (False).
    // 4. A_i - 1 == A_j + 1  =>  A_i = A_j + 2 (False, as A_i < A_j).
    // 
    // Wait! Is it possible that A_i > A_j? If A_i > A_j, by symmetry, let's swap or consider general pairs.
    // For any pair (u, v) where u = A_i and v = A_j (with i < j):
    // If u == v, they always match for any X.
    // If u != v:
    // Let's assume u < v. We need u' == v'.
    // The only way u' == v' when u < v is if u increases and v decreases:
    // u' = u + 1 (requires u <= X)
    // v' = v - 1 (requires v > X, i.e., X < v)
    // So we need u + 1 = v - 1 => v - u = 2, and u <= X <= v - 1.
    // If v - u != 2, it's impossible to fix this pair with *any* single operation X.
    // What if u > v? By symmetry, we need u - 1 = v + 1 => u - v = 2, and v <= X <= u - 1.
    // 
    // Therefore, for every pair (A_i, A_{N-1-i}) with A_i != A_{N-1-i}:
    // We must have |A_i - A_{N-1-i}| == 2.
    // Furthermore, all such pairs must agree on the valid range of X, OR there must be 
    // at most one required interval for X, and all required pairs must have their intervals 
    // overlapping to a single valid X.
    // Actually, since we can pick *any* X, let's see what X is forced by each mismatched pair.
    // For a mismatched pair with min = M, max = M + 2:
    // X must be in the range [M, M+1] (since A_i <= X < A_j implies X >= M and X < M+2, so X can be M or M+1).
    // Wait, the condition is: u <= X and X < v. Since v - u = 2, let u = M, v = M+2.
    // Then M <= X and X < M+2. Integer X can be M or M+1.
    // So each mismatched pair with difference 2 imposes that X must be either M or M+1 (where M = min(A_i, A_j)).
    // Wait, let's check: if u = M, v = M+2.
    // u <= X => M <= X.
    // v > X => M + 2 > X => X <= M + 1.
    // So X must be in [M, M+1]. Thus X can be M or M+1.
    // 
    // What if there are multiple mismatched pairs?
    // Each mismatched pair (if |diff| == 2) restricts X to a specific set of integer values.
    // Since the total number of test cases and N are up to 2 * 10^5, we can collect all restrictions on X 
    // or just check if all mismatched pairs give the exact same restriction, or if we can find a common X.
    // Wait, can X be a real number? "Choose an integer X." Yes, X is an integer.
    // For a pair with u < v and v - u = 2 (u = M, v = M+2):
    // X can be M or M+1.
    // Let's collect the allowed integer values of X for each mismatched pair.
    // A mismatched pair with |A_i - A_j| != 2 is impossible to fix, so answer is No.
    // If |A_i - A_j| == 2, let M = min(A_i, A_j). The allowed X values are {M, M+1}.
    // We need to find if there is an integer X that is allowed by *all* mismatched pairs.
    // If there are no mismatched pairs, any X works (e.g., X = 0).
    // If there are mismatched pairs, we can intersect their allowed sets of X.
    // Since each pair allows at the most 2 values of X ({M, M+1}), the intersection can be found easily.
    // Even simpler: we can just find the valid X candidates. Since there are at most 2 candidates per pair, 
    // we can take the intersection of all sets of candidates.
    // Wait, is the set of candidates always of size at most 2? Yes, {M, M+1}.
    // Let's maintain the possible set of X values. Initially, any X is possible (or we can intersect as we go).
    
    set<long long> possible_X;
    bool first = true;

    for (int i = 0; i < n / 2; ++i) {
        long long u = a[i];
        long long v = a[n - 1 - i];
        if (u == v) {
            continue;
        }
        if (abs(u - v) != 2) {
            cout << "No\n";
            return;
        }
        long long M = min(u, v);
        set<long long> current_pair_X = {M, M + 1};

        if (first) {
            possible_X = current_pair_X;
            first = false;
        } else {
            set<long long> intersection;
            for (long long x : possible_X) {
                if (current_pair_X.count(x)) {
                    intersection.insert(x);
                }
            }
            possible_X = intersection;
            if (possible_X.empty()) {
                cout << "No\n";
                return;
            }
        }
    }

    cout << "Yes\n";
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