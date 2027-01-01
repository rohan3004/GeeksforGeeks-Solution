#include <algorithm>
#include <vector>
using namespace std;

class Solution {
  public:
    int minDecreasingSub(vector<int>& A) {
        vector<int> tails;

        for (int x : A) {
            // Find the first tail strictly greater than x
            auto it = upper_bound(tails.begin(), tails.end(), x);

            if (it == tails.end()) {
                // No existing subsequence can accept x; start a new one
                tails.push_back(x);
            } else {
                // Append x to this subsequence, updating its tail
                *it = x;
            }
        }

        return tails.size();
    }
};