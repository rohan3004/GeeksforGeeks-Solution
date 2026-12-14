class Solution {
  public:
    int bfs(int start, const vector<vector<int>>& graph, vector<bool>& visited) {
        queue<int> q;
        q.push(start);
        visited[start] = true;
        int count = 0;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            count++;

            for (int next : graph[curr]) {
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
        return count;
    }

    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), revAdj(n + 1);
        for (const auto& gate : gates) {
            int u = gate[0];
            int v = gate[1];
            adj[u].push_back(v);
            revAdj[v].push_back(u);
        }

        // Step 1: Find a candidate mother vertex in the reversed graph
        vector<bool> visited(n + 1, false);
        int cand = -1;
        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                bfs(i, revAdj, visited);
                cand = i;
            }
        }

        // Step 2: Verify that cand can reach all rooms in the reversed graph
        fill(visited.begin(), visited.end(), false);
        if (bfs(cand, revAdj, visited) < n) {
            return 0;
        }

        // Step 3: Count all rooms reachable from cand in the original graph (its SCC)
        fill(visited.begin(), visited.end(), false);
        return bfs(cand, adj, visited);
    }
};