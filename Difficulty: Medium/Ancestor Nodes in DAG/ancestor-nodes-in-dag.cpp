class Solution {
  private:
    void dfs(int ancestor, int curr, const vector<vector<int>> &adj,
             vector<vector<int>> &res) {
        for (int next : adj[curr]) {
            if (res[next].empty() || res[next].back() != ancestor) {
                res[next].push_back(ancestor);
                dfs(ancestor, next, adj, res);
            }
        }
    }

  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int V = adj.size();
        vector<vector<int>> res(V);

        for (int u = 0; u < V; ++u) {
            dfs(u, u, adj, res);
        }

        return res;
    }
};