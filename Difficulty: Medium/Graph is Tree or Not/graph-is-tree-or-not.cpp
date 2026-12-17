#include <vector>
#include <numeric>
using namespace std;

class Solution {
    vector<int> parent, rank_;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // Path halving
            x = parent[x];
        }
        return x;
    }

    bool unite(int u, int v) {
        int ru = find(u), rv = find(v);
        if (ru == rv) return false; // Cycle, self-loop, or parallel edge
        if (rank_[ru] < rank_[rv]) swap(ru, rv);
        parent[rv] = ru;
        if (rank_[ru] == rank_[rv]) rank_[ru]++;
        return true;
    }

public:
    bool isTree(int V, vector<vector<int>>& edges) {
        if ((int)edges.size() != V - 1) return false;

        parent.resize(V);
        iota(parent.begin(), parent.end(), 0);
        rank_.assign(V, 0);

        for (const auto& e : edges) {
            if (!unite(e[0], e[1])) return false;
        }
        return true;
    }
};