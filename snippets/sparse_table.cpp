#include <algorithm>
#include <vector>
using namespace std;

template <class T>
struct SparseTable {
    int n, lg;
    vector<int> log_table;
    vector<vector<T>> st;

    SparseTable() = default;
    explicit SparseTable(const vector<T>& a) { build(a); }

    T merge(const T& a, const T& b) const {
        return min(a, b);
    }

    void build(const vector<T>& a) {
        n = (int)a.size();
        log_table.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) log_table[i] = log_table[i >> 1] + 1;
        lg = log_table[n] + 1;
        st.assign(lg, vector<T>(n));
        st[0] = a;
        for (int j = 1; j < lg; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                st[j][i] = merge(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    T query(int l, int r) const {
        int j = log_table[r - l + 1];
        return merge(st[j][l], st[j][r - (1 << j) + 1]);
    }
};
