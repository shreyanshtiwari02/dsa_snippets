#include <numeric>
#include <vector>
using namespace std;

struct DSU {
    vector<int> parent, sz;

    DSU() = default;
    explicit DSU(int n) { init(n); }

    void init(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        sz.assign(n, 1);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }

    int size(int x) { return sz[find(x)]; }
};
