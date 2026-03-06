#include <set>
#include <vector>
using namespace std;

#if __has_include(<ext/pb_ds/assoc_container.hpp>) && __has_include(<ext/pb_ds/tree_policy.hpp>)
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
#else
template <class T>
struct ordered_set {
    set<T> s;

    void insert(const T& x) { s.insert(x); }

    int order_of_key(const T& x) const {
        return (int)distance(s.begin(), s.lower_bound(x));
    }

    typename set<T>::const_iterator find_by_order(int k) const {
        if (k < 0 || k >= (int)s.size()) return s.end();
        auto it = s.begin();
        advance(it, k);
        return it;
    }
};
#endif
