#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
  public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int, int> freq;
        freq.reserve(arr.size()); // Reduces rehashing overhead

        int maxFreq = 0;
        for (int num : arr) {
            maxFreq = max(maxFreq, ++freq[num]);
        }

        return maxFreq;
    }
};