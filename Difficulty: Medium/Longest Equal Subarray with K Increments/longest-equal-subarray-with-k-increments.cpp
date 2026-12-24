
class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();
        deque<int> dq; // indices with values in strictly decreasing order
        long long windowSum = 0;
        int left = 0, maxLen = 0;

        for (int right = 0; right < n; ++right) {
            windowSum += arr[right];

            while (!dq.empty() && arr[dq.back()] <= arr[right]) {
                dq.pop_back();
            }
            dq.push_back(right);

            while (1LL * arr[dq.front()] * (right - left + 1) - windowSum > k) {
                windowSum -= arr[left];
                if (dq.front() == left) {
                    dq.pop_front();
                }
                ++left;
            }

            maxLen = max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};