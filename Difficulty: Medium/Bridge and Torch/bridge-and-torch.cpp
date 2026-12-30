#include <algorithm>
#include <vector>

using namespace std;

class Solution {
  public:
    int minTime(vector<int>& times) {
        sort(times.begin(), times.end());

        int n = times.size();
        long long totalTime = 0;

        while (n >= 4) {
            long long strategy1 = (long long)times[0] + 2LL * times[1] + times[n - 1];
            long long strategy2 = 2LL * times[0] + times[n - 2] + times[n - 1];

            totalTime += min(strategy1, strategy2);
            n -= 2;
        }

        if (n == 3) {
            totalTime += (long long)times[0] + times[1] + times[2];
        } else if (n == 2) {
            totalTime += times[1];
        } else if (n == 1) {
            totalTime += times[0];
        }

        return static_cast<int>(totalTime);
    }
};