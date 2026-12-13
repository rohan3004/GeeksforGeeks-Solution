#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> visitedTime(n, 0);
        int timer = 1;
        int longest = -1;

        for (int i = 0; i < n; ++i) {
            if (visitedTime[i] != 0) continue;

            int startTime = timer;
            int curr = i;

            while (curr != -1 && visitedTime[curr] == 0) {
                visitedTime[curr] = timer++;
                curr = adj[curr].empty() ? -1 : adj[curr][0];
            }

            if (curr != -1 && visitedTime[curr] >= startTime) {
                longest = max(longest, timer - visitedTime[curr]);
            }
        }

        return longest;
    }
};