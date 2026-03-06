#include <vector>
using namespace std;

struct Sieve {
    int n;
    vector<int> spf;
    vector<int> primes;

    Sieve() = default;
    explicit Sieve(int n_) { init(n_); }

    void init(int n_) {
        n = n_;
        spf.assign(n + 1, 0);
        primes.clear();
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                long long x = 1LL * p * i;
                if (x > n || p > spf[i]) break;
                spf[x] = p;
            }
        }
    }

    bool is_prime(int x) const {
        return x >= 2 && spf[x] == x;
    }

    vector<pair<int, int>> factorize(int x) const {
        vector<pair<int, int>> res;
        while (x > 1) {
            int p = spf[x], cnt = 0;
            while (x % p == 0) {
                x /= p;
                cnt++;
            }
            res.push_back({p, cnt});
        }
        return res;
    }
};
