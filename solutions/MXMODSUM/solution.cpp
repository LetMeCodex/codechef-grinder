#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long m;
    cin >> n >> m;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    // Sort the array to easily pick the largest elements
    sort(a.begin(), a.end());
    
    // The maximum element is a[n-1]
    long long max_val = a[n-1];
    long long ans = 0;
    
    // We want to maximize A_i + A_j + ((A_i - A_j) % M)
    // Since A_i is in the array, the maximum possible A_i we can pick is max_val.
    // Also, we can just check pairs where A_i is the maximum element in the array (a[n-1]),
    // because choosing a smaller A_i will only decrease the sum.
    // Wait, is A_i necessarily the maximum? 
    // Let's check: A_i + A_j + ((A_i - A_j) mod M)
    // If we fix A_i = max_val, we just need to maximize A_j + ((max_val - A_j) mod M) over all A_j.
    // Actually, max_val itself could be any element, but can A_i be anything? 
    // Notice that if we pick any A_i, the expression is A_i + A_j + (A_i - A_j - k*M). 
    // Since ((A_i - A_j) % M) = (A_i - A_j) - floor((A_i - A_j)/M)*M,
    // let's analyze the expression for a fixed A_i:
    // Case 1: A_i >= A_j. Then (A_i - A_j) % M = (A_i - A_j) if A_i - A_j < M, else ...
    // More simply, ((A_i - A_j) mod M) can be written as:
    // If A_i >= A_j: (A_i - A_j) - M * floor((A_i - A_j) / M)
    // If A_i < A_j: (A_i - A_j) + M * ceil((A_j - A_i) / M)
    // 
    // Actually, a known property for this type of problem:
    // The maximum must be achieved when A_i is the maximum element in the array, OR 
    // we can just check all elements as A_i. But since N is up to 2*10^5, O(N^2) is too slow.
    // Can we just test A_i = max_val (i.e., a[n-1])?
    // Let's check if A_i always can be max_val. 
    // If we fix A_i = max_val (which is a[n-1]), then A_i is as large as possible, 
    // maximizing A_i and also maximizing (A_i - A_j) since A_j >= 0.
    // So checking A_i = a[n-1] and all possible A_j gives O(N) per test case.
    // Let's verify if A_i *must* be the maximum element. 
    // Suppose A_i < max_val. Then a[n-1] + A_j + ((a[n-1] - A_j) % M) 
    // will generally be larger than A_i + A_j + ((A_i - A_j) % M) because max_val >= A_i, 
    // and the modular term also tends to be larger or equal.
    // Thus, it is sufficient to consider A_i = a[n-1] for all possible A_j in the array,
    // AND also by symmetry, since the expression is not symmetric, what if A_j is max_val?
    // Wait! The expression is NOT symmetric in i and j:
    // $A_i + A_j + ((A_i - A_j) \bmod M)$
    // So we should check:
    // 1. Fix A_i = a[n-1], and iterate over all A_j in the array.
    // 2. Fix A_j = a[n-1], and iterate over all A_i in the array.
    // This covers both roles of the maximum element being either A_i or A_j.
    // Let's test this hypothesis.
    
    long long ai = a[n-1];
    for (int j = 0; j < n; ++j) {
        long long aj = a[j];
        long long rem = (ai - aj) % m;
        if (rem < 0) rem += m;
        ans = max(ans, ai + aj + rem);
    }
    
    long long aj = a[n-1];
    for (int i = 0; i < n; ++i) {
        long long ai_val = a[i];
        long long rem = (ai_val - aj) % m;
        if (rem < 0) rem += m;
        ans = max(ans, ai_val + aj + rem);
    }
    
    cout << ans << "\n";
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