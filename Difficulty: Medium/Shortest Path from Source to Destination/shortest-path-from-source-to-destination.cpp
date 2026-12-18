class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int V = adj.size();
        const long long INF = LLONG_MAX;

        // dist[u] = shortest distance from u to dest
        vector<long long> dist(V + 1, INF);
        priority_queue<pair<long long, int>,
                       vector<pair<long long, int>>,
                       greater<pair<long long, int>>> pq;

        dist[dest] = 0;
        pq.push({0, dest});

        // 1. Reverse Dijkstra from dest
        while (!pq.empty()) {
            long long d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;

            for (const auto &edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[src] == INF) return {-1};

        // 2. Greedily build the lexicographically smallest shortest path
        vector<int> path;
        path.push_back(src);
        int curr = src;

        while (curr != dest) {
            int nextNode = -1;
            for (const auto &edge : adj[curr - 1]) {
                int v = edge[0];
                int w = edge[1];
                if (dist[v] != INF && dist[curr] == dist[v] + w) {
                    if (nextNode == -1 || v < nextNode) {
                        nextNode = v;
                    }
                }
            }
            curr = nextNode;
            path.push_back(curr);
        }

        return path;
    }
};