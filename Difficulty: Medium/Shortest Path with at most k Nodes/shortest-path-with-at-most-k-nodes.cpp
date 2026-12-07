class Solution {
  public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        // Build adjacency list: u -> {v, weight}
        vector<vector<pair<int, int>>> adj(V);
        for (const auto& e : edges) {
            adj[e[0]].push_back({e[1], e[2]});
        }

        // dist[i] stores the minimum cost to reach node i
        vector<int> dist(V, 1e9);
        dist[src] = 0;

        // Queue stores {stops_used, {current_node, current_cost}}
        // Using BFS levels by number of stops (edges taken = stops + 1)
        queue<pair<int, pair<int, int>>> q;
        q.push({0, {src, 0}});

        while (!q.empty()) {
            auto [stops, node_info] = q.front();
            q.pop();
            auto [u, cost] = node_info;

            // At most k intermediate nodes means at most k + 1 edges (stops <= k)
            if (stops > k) continue;

            for (const auto& [v, weight] : adj[u]) {
                if (cost + weight < dist[v]) {
                    dist[v] = cost + weight;
                    q.push({stops + 1, {v, dist[v]}});
                }
            }
        }

        return dist[dst] == 1e9 ? -1 : dist[dst];
    }
};