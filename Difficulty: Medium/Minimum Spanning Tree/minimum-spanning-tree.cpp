#include <climits>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = adj.size();
        using P = pair<int, int>; // {weight, vertex}
        priority_queue<P, vector<P>, greater<P>> pq;

        vector<bool> inMST(V, false);
        vector<int> minKey(V, INT_MAX);

        minKey[0] = 0;
        pq.push({0, 0});

        int totalWeight = 0;
        int visitedCount = 0;

        while (!pq.empty() && visitedCount < V) {
            auto [w, u] = pq.top();
            pq.pop();

            if (inMST[u]) continue;

            inMST[u] = true;
            totalWeight += w;
            visitedCount++;

            for (const auto &edge : adj[u]) {
                int v = edge[0];
                int wt = edge[1];
                if (!inMST[v] && wt < minKey[v]) {
                    minKey[v] = wt;
                    pq.push({wt, v});
                }
            }
        }

        return totalWeight;
    }
};