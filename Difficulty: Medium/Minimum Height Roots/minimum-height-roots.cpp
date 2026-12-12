#include <vector>
#include <queue>

using namespace std;

class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = adj.size();
        if (V == 1) return {0};
        if (V == 2) return {0, 1};

        vector<int> degree(V, 0);
        queue<int> q;

        for (int i = 0; i < V; ++i) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int remaining = V;
        while (remaining > 2) {
            int leafCount = q.size();
            remaining -= leafCount;

            for (int i = 0; i < leafCount; ++i) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (--degree[v] == 1) {
                        q.push(v);
                    }
                }
            }
        }

        vector<int> centers;
        while (!q.empty()) {
            centers.push_back(q.front());
            q.pop();
        }
        return centers;
    }
};