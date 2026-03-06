#include "snippets/binary_lifting_lca.cpp"
#include "snippets/dijkstra.cpp"
#include "snippets/dsu.cpp"
#include "snippets/fast_io.cpp"
#include "snippets/fenwick_tree.cpp"
#include "snippets/modint.cpp"
#include "snippets/segment_tree.cpp"
#include "snippets/sieve.cpp"
#include "snippets/trie.cpp"

int main() {
    Trie trie;
    trie.insert("abc");

    DSU dsu(5);
    dsu.unite(0, 1);

    SegmentTree<int> st(5, 0);
    st.add_point(0, 3);

    Fenwick<int> fw(5);
    fw.add(0, 2);

    vector<vector<pair<int, int>>> g(2);
    g[0].push_back({1, 5});
    auto dist = dijkstra(0, g);

    LCA lca(3);
    lca.add_edge(0, 1);
    lca.add_edge(0, 2);
    lca.build(0);

    Sieve sieve(20);
    auto f = sieve.factorize(18);

    using Mint = ModInt<1000000007>;
    Mint x = 2, y = 3;
    auto z = x * y;

    fast_io();
    return trie.contains("abc") && dsu.same(0, 1) && st.query(0, 0) == 3 &&
           fw.sum(0, 0) == 2 && dist[1] == 5 && lca.query(1, 2) == 0 &&
           sieve.is_prime(19) && z.v == 6 ? 0 : 1;
}
