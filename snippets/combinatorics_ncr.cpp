#include <vector>
using namespace std;

template <int MOD>
struct Comb {
    vector<long long> fact, inv_fact;

    long long mod_pow(long long a, long long e) const {
        long long res = 1;
        while (e > 0) {
            if (e & 1) res = res * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return res;
    }

    Comb() = default;
    explicit Comb(int n) { init(n); }

    void init(int n) {
        fact.resize(n + 1);
        inv_fact.resize(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv_fact[n] = mod_pow(fact[n], MOD - 2);
        for (int i = n; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % MOD;
    }

    long long ncr(int n, int r) const {
        if (r < 0 || r > n) return 0;
        return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
    }
};
