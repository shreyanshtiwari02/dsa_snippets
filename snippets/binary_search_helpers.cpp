#include <functional>
using namespace std;

template <class F>
long long first_true(long long lo, long long hi, F pred) {
    hi++;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

template <class F>
long long last_true(long long lo, long long hi, F pred) {
    lo--;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (pred(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}
