class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long rangeLen = (long long)r - l + 1;
        if (n > 2 * rangeLen - 1) {
            return {-1};
        }

        int peakIdx = max(1LL, n - rangeLen);
        vector<int> ans;
        ans.reserve(n);

        // Strictly increasing part up to peak r
        for (int i = 0; i <= peakIdx; ++i) {
            ans.push_back(r - peakIdx + i);
        }

        // Strictly decreasing part after peak r
        for (int i = 1; i < n - peakIdx; ++i) {
            ans.push_back(r - i);
        }

        return ans;
    }
};