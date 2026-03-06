#include <vector>
using namespace std;

template <class T>
struct LazySegmentTree {
    int n;
    vector<T> st, lazy;

    LazySegmentTree() = default;
    explicit LazySegmentTree(int n_) { init(n_); }

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        st.assign(2 * n, T{});
        lazy.assign(2 * n, T{});
    }

    void apply(int p, int l, int r, T val) {
        st[p] += (r - l + 1) * val;
        lazy[p] += val;
    }

    void push(int p, int l, int r) {
        if (lazy[p] == T{} || l == r) return;
        int m = (l + r) >> 1;
        apply(p << 1, l, m, lazy[p]);
        apply(p << 1 | 1, m + 1, r, lazy[p]);
        lazy[p] = T{};
    }

    void add(int ql, int qr, T val) { add(1, 0, n - 1, ql, qr, val); }

    void add(int p, int l, int r, int ql, int qr, T val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(p, l, r, val);
            return;
        }
        push(p, l, r);
        int m = (l + r) >> 1;
        add(p << 1, l, m, ql, qr, val);
        add(p << 1 | 1, m + 1, r, ql, qr, val);
        st[p] = st[p << 1] + st[p << 1 | 1];
    }

    T query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }

    T query(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return T{};
        if (ql <= l && r <= qr) return st[p];
        push(p, l, r);
        int m = (l + r) >> 1;
        return query(p << 1, l, m, ql, qr) + query(p << 1 | 1, m + 1, r, ql, qr);
    }
};
