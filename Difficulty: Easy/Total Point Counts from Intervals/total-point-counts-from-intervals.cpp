class Solution {
public:
    vector<int> pointCounts(int n, vector<vector<int>>& intervals) {
        vector<int> res(n, 0);

        for (const auto& interval : intervals) {
            int l = interval[0];
            int r = interval[1];
            int count = interval[2];

            res[l] += count;
            if (r + 1 < n) {
                res[r + 1] -= count;
            }
        }

        for (int i = 1; i < n; ++i) {
            res[i] += res[i - 1];
        }

        return res;
    }
};