#include <vector>
using namespace std;

template <class T>
struct Fenwick {
    int n;
    vector<T> bit;

    Fenwick() = default;
    explicit Fenwick(int n_) { init(n_); }

    void init(int n_) {
        n = n_;
        bit.assign(n + 1, T{});
    }

    void add(int idx, T val) {
        for (++idx; idx <= n; idx += idx & -idx) bit[idx] += val;
    }

    T sum_prefix(int idx) const {
        T res{};
        for (++idx; idx > 0; idx -= idx & -idx) res += bit[idx];
        return res;
    }

    T sum(int l, int r) const {
        if (l > r) return T{};
        return sum_prefix(r) - (l ? sum_prefix(l - 1) : T{});
    }
};
