class Solution {
  public:
    vector<int> rotation(int n) {
        // 1-indexed Fenwick Tree initialized with 1 at every position in O(n)
        vector<int> bit(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            bit[i] += 1;
            int parent = i + (i & -i);
            if (parent <= n) {
                bit[parent] += bit[i];
            }
        }

        // Largest power of 2 <= n for binary lifting
        int maxStep = 1;
        while ((maxStep << 1) <= n) {
            maxStep <<= 1;
        }

        vector<int> ans(n);
        int cur = 0; // 0-indexed rank of the current front among remaining slots

        for (int k = 1; k <= n; ++k) {
            int remaining = n - k + 1;
            cur = (cur + k) % remaining;

            // Find the (cur + 1)-th available slot (1-indexed)
            int idx = 0;
            int target = cur + 1;
            for (int step = maxStep; step > 0; step >>= 1) {
                if (idx + step <= n && bit[idx + step] < target) {
                    idx += step;
                    target -= bit[idx];
                }
            }
            int pos = idx + 1; // 1-indexed slot

            ans[pos - 1] = k;

            // Mark slot `pos` as occupied
            for (int i = pos; i <= n; i += i & -i) {
                bit[i] -= 1;
            }
        }

        return ans;
    }
};