#include <cstdint>
#include <string>
#include <vector>
using namespace std;

struct RollingHash {
    static constexpr uint64_t BASE = 911382323;

    vector<uint64_t> h, p;

    RollingHash() = default;
    explicit RollingHash(const string& s) { build(s); }

    void build(const string& s) {
        int n = (int)s.size();
        h.assign(n + 1, 0);
        p.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h[i + 1] = h[i] * BASE + (unsigned char)s[i] + 1;
            p[i + 1] = p[i] * BASE;
        }
    }

    uint64_t get(int l, int r) const {
        return h[r + 1] - h[l] * p[r - l + 1];
    }
};
