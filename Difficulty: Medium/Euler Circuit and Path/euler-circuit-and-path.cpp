#include <vector>
#include <queue>
using namespace std;

class Solution {
  public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        int V = adj.size();

        // Find the first vertex with at least one edge
        int start = -1;
        for (int i = 0; i < V; i++) {
            if (!adj[i].empty()) {
                start = i;
                break;
            }
        }

        // A graph with no edges trivially has an Eulerian Circuit
        if (start == -1) return 2;

        // Iterative BFS to check connectivity of all non-zero degree vertices
        vector<bool> visited(V, false);
        queue<int> q;
        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        // Verify connectivity and count odd-degree vertices
        int oddDegreeCount = 0;
        for (int i = 0; i < V; i++) {
            if (!adj[i].empty() && !visited[i]) {
                return 0; // Edges exist in multiple disconnected components
            }
            if (adj[i].size() % 2 != 0) {
                oddDegreeCount++;
            }
        }

        if (oddDegreeCount == 0) return 2; // Eulerian Circuit
        if (oddDegreeCount == 2) return 1; // Eulerian Path
        return 0;                          // Neither
    }
};