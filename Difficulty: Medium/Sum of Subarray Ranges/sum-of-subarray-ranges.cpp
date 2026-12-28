#include <stack>
#include <vector>

using namespace std;

class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = arr.size();
        long long totalSum = 0;
        stack<int> st;

        // 1. Add the contribution of each element as a subarray MAXIMUM
        // Maintain a monotonically decreasing stack of indices
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || arr[st.top()] <= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;

                long long count = 1LL * (mid - left) * (right - mid);
                totalSum += count * arr[mid];
            }
            if (i < n) st.push(i);
        }

        // 2. Subtract the contribution of each element as a subarray MINIMUM
        // Maintain a monotonically increasing stack of indices
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || arr[st.top()] >= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;

                long long count = 1LL * (mid - left) * (right - mid);
                totalSum -= count * arr[mid];
            }
            if (i < n) st.push(i);
        }

        return static_cast<int>(totalSum);
    }
};