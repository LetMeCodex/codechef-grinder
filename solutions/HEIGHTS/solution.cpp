#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    map<long long, int> freq;
    long long max_val = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        freq[a[i]]++;
        max_val = max(max_val, a[i]);
    }

    // Count how many elements appear only once
    int single_count = 0;
    for (auto& pair : freq) {
        if (pair.second == 1) {
            single_count++;
        }
    }

    if (single_count == 0) {
        cout << 0 << "\n";
        return;
    }

    if (single_count > 1) {
        // We can pair up each unique single element by moving them to the largest element.
        // Since max_val has at least 1 count (or more), we can increase each single
        // (except the largest one if it's the unique max and we can't share safely without adding extra moves)
        // Wait, standard logic:
        // If there are multiple single elements, we can just increment each of them one by one.
        // Wait, if max_val has frequency 1, moving a single element to max_val will make max_val have frequency 2,
        // but then the original max_val itself becomes a single element!
        // Let's be precise:
        // If max_val has frequency 1, and there are other single elements, we can move all other single elements
        // to max_val. Then max_val's frequency becomes freq[max_val] + (single_count - 1) = 1 + single_count - 1 = single_count >= 2.
        // But what about the maximum element itself? It was the largest. If we move another single element to it,
        // it just absorbs it. But wait, max_val has frequency 1 initially. If we move one single element to it, its count becomes 2.
        // What about the remaining (single_count - 1) single elements? We can move them to max_val as well!
        // So all single elements can be moved to max_val, increasing max_val's count to 1 + single_count.
        // Thus, we only need single_count operations!
        // UNLESS single_count == 1 and that single element IS the maximum element and its frequency is 1, 
        // and all other elements have frequency >= 2. In that case, we can't move it to anything larger, 
        // so we have to move it to some other element (making that element's count + 1), which takes 2 operations.
        // Let's check all cases carefully.
    }

    // Let's refine the logic:
    // Find maximum element
    long long mx = -1;
    for (auto& p : freq) {
        if (p.first > mx) {
            mx = p.first;
        }
    }

    if (single_count == 0) {
        cout << 0 << "\n";
        return;
    }

    if (single_count > 1) {
        cout << (single_count + 1) / 2 << "\n";
        return;
    }

    // If single_count == 1:
    // Let the unique single element be `s`.
    long long s = -1;
    for (auto& p : freq) {
        if (p.second == 1) {
            s = p.first;
            break;
        }
    }

    // If this single element is NOT the maximum element, we can move it to the maximum element.
    // This takes 1 operation. The maximum element's count becomes freq[mx] + 1 (which is >= 2), 
    // and `s` is gone. So total operations = 1.
    if (s < mx) {
        cout << 1 << "\n";
        return;
    }

    // If this single element IS the maximum element (i.e., s == mx):
    // Since single_count == 1, `mx` is the ONLY element with frequency 1.
    // Are there any elements with frequency > 2? 
    // If there is any element with frequency >= 2, we can take one of the instances of `mx` (wait, `mx` only has frequency 1!).
    // Ah, `mx` has frequency 1. So we can't take another instance of `mx`. 
    // We have to change `mx` to something else. But `mx` is the maximum! If we change it to something smaller, 
    // it won't help unless there's another element we can match it with.
    // Wait, if `s == mx` and its frequency is 1, and all other elements have frequency >= 2:
    // Can we move `mx` to `mx - something`? No, we need to increase heights ("Chef can *increase* the height").
    // Wait! The problem says: "Chef can increase the height of any student to any value he likes."
    // So if `s == mx`, we can't increase its height to anything larger because it's already the maximum.
    // Wait, we CAN increase its height to even larger (e.g., mx + 1), but then it becomes a new maximum with frequency 1, 
    // which doesn't solve anything (it's still sad).
    // Instead, we must increase the height of *another* element. Which one?
    // An element that has frequency >= 2. We can take one student from a group of size >= 2 and increase their height to `mx + 1`!
    // That way, that student joins `mx` (forming a group of 2 at height `mx + 1`), and the old group still has size >= 1.
    // How many operations does this take? 
    // 1 operation to move someone to `mx + 1` (so `mx` and that someone form a pair at `mx + 1`).
    // Wait, let's check if there is any element with frequency > 2.
    bool has_greater_than_2 = false;
    for (auto& p : freq) {
        if (p.second > 2) {
            has_greater_than_2 = true;
            break;
        }
    }

    if (has_greater_than_2) {
        cout << 1 << "\n";
    } else {
        // If all other elements have frequency exactly 2, we can't steal from them without leaving someone alone.
        // Wait, if we take one from a group of 2, that group becomes a group of 1 (a new single!), 
        // and it joins `mx` at `mx + 1`. So now `mx` is paired, but the other group is now single. 
        // Thus we need 2 operations (one to fix the new single).
        cout << 2 << "\n";
    }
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