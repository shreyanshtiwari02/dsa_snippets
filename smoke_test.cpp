#include "snippets/binary_lifting_lca.cpp"
#include "snippets/binary_search_helpers.cpp"
#include "snippets/combinatorics_ncr.cpp"
#include "snippets/dijkstra.cpp"
#include "snippets/dsu.cpp"
#include "snippets/fast_io.cpp"
#include "snippets/fenwick_tree.cpp"
#include "snippets/kmp.cpp"
#include "snippets/lazy_segment_tree.cpp"
#include "snippets/matrix_exponentiation.cpp"
#include "snippets/modint.cpp"
#include "snippets/ordered_set_pbds.cpp"
#include "snippets/rolling_hash.cpp"
#include "snippets/segment_tree.cpp"
#include "snippets/sieve.cpp"
#include "snippets/sparse_table.cpp"
#include "snippets/topological_sort.cpp"
#include "snippets/trie.cpp"
#include "snippets/z_function.cpp"

int main() {
    Trie trie;
    trie.insert("abc");

    DSU dsu(5);
    dsu.unite(0, 1);

    SegmentTree<int> st(5, 0);
    st.add_point(0, 3);

    Fenwick<int> fw(5);
    fw.add(0, 2);

    LazySegmentTree<long long> lst(5);
    lst.add(1, 3, 4);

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

    SparseTable<int> spt(vector<int>{5, 2, 7, 1});
    auto occ = kmp_search("ababa", "aba");
    auto zf = z_function("aaaa");
    RollingHash rh("abcd");

    vector<vector<int>> dag(3);
    dag[0].push_back(1);
    dag[1].push_back(2);
    auto topo = topological_sort(dag);

    long long ft = first_true(0, 10, [](long long v) { return v * v >= 20; });
    long long lt = last_true(0, 10, [](long long v) { return v * v <= 20; });

    Comb<1000000007> comb(10);

    Matrix<long long> fib(2, 2);
    fib.a = {{1, 1}, {1, 0}};
    auto fib5 = mat_pow(fib, 5);

    ordered_set<int> os;
    os.insert(3);
    os.insert(7);

    fast_io();
    return trie.contains("abc") && dsu.same(0, 1) && st.query(0, 0) == 3 &&
           fw.sum(0, 0) == 2 && lst.query(1, 3) == 12 && dist[1] == 5 &&
           lca.query(1, 2) == 0 && sieve.is_prime(19) && z.v == 6 &&
           spt.query(1, 3) == 1 && occ.size() == 2 && zf[1] == 3 &&
           rh.get(1, 2) == RollingHash("abcd").get(1, 2) && topo.size() == 3 &&
           ft == 5 && lt == 4 && comb.ncr(5, 2) == 10 && fib5.a[0][1] == 5 &&
           *os.find_by_order(1) == 7 && os.order_of_key(7) == 1 ? 0 : 1;
}
