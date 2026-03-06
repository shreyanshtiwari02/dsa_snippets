#include <vector>
using namespace std;

struct LCA {
    int n, lg;
    vector<int> depth;
    vector<vector<int>> up;
    vector<vector<int>> g;

    LCA() = default;
    explicit LCA(int n_) { init(n_); }

    void init(int n_) {
        n = n_;
        lg = 1;
        while ((1 << lg) <= n) lg++;
        depth.assign(n, 0);
        up.assign(lg, vector<int>(n, 0));
        g.assign(n, {});
    }

    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void build(int root = 0) {
        dfs(root, root);
    }

    void dfs(int u, int p) {
        up[0][u] = p;
        for (int j = 1; j < lg; j++) {
            up[j][u] = up[j - 1][up[j - 1][u]];
        }
        for (int v : g[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            dfs(v, u);
        }
    }

    int kth_ancestor(int u, int k) const {
        for (int j = 0; j < lg; j++) {
            if (k & (1 << j)) u = up[j][u];
        }
        return u;
    }

    int query(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);
        a = kth_ancestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        for (int j = lg - 1; j >= 0; j--) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        return up[0][a];
    }
};
