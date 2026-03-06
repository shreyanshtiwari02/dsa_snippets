#include <vector>
using namespace std;

template <class T>
struct SegmentTree {
    int n;
    T id;
    vector<T> st;

    SegmentTree() = default;
    SegmentTree(int n_, T identity) { init(n_, identity); }

    void init(int n_, T identity) {
        n = 1;
        while (n < n_) n <<= 1;
        id = identity;
        st.assign(2 * n, id);
    }

    T merge(const T& a, const T& b) const {
        return a + b;
    }

    void set_point(int p, T val) {
        p += n;
        st[p] = val;
        for (p >>= 1; p; p >>= 1) {
            st[p] = merge(st[p << 1], st[p << 1 | 1]);
        }
    }

    void add_point(int p, T delta) {
        p += n;
        st[p] = merge(st[p], delta);
        for (p >>= 1; p; p >>= 1) {
            st[p] = merge(st[p << 1], st[p << 1 | 1]);
        }
    }

    T query(int l, int r) const {
        T left = id, right = id;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = merge(left, st[l++]);
            if (r & 1) right = merge(st[--r], right);
        }
        return merge(left, right);
    }
};
