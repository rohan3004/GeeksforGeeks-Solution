class Solution {
    void dfs(int u, const vector<vector<int>>& adj, vector<int>& disc,
             vector<int>& low, vector<char>& inStack, stack<int>& st,
             int& timer, int& sccCount) {
        disc[u] = low[u] = timer++;
        st.push(u);
        inStack[u] = 1;

        for (int v : adj[u]) {
            if (disc[v] == -1) {
                // Tree edge: recurse and propagate lowest reachable discovery time
                dfs(v, adj, disc, low, inStack, st, timer, sccCount);
                low[u] = min(low[u], low[v]);
            } else if (inStack[v]) {
                // Back/cross edge to a vertex still in the current SCC search
                low[u] = min(low[u], disc[v]);
            }
        }

        // u is the root of an SCC
        if (low[u] == disc[u]) {
            sccCount++;
            while (true) {
                int node = st.top();
                st.pop();
                inStack[node] = 0;
                if (node == u) break;
            }
        }
    }

  public:
    int countSCC(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<int> disc(V, -1), low(V, 0);
        vector<char> inStack(V, 0);
        stack<int> st;
        int timer = 0, sccCount = 0;

        for (int i = 0; i < V; ++i) {
            if (disc[i] == -1) {
                dfs(i, adj, disc, low, inStack, st, timer, sccCount);
            }
        }

        return sccCount;
    }
};