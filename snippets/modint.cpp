#include <cstdint>
using namespace std;

template <int MOD>
struct ModInt {
    int v;

    ModInt(long long x = 0) {
        x %= MOD;
        if (x < 0) x += MOD;
        v = (int)x;
    }

    ModInt& operator+=(const ModInt& other) {
        v += other.v;
        if (v >= MOD) v -= MOD;
        return *this;
    }

    ModInt& operator-=(const ModInt& other) {
        v -= other.v;
        if (v < 0) v += MOD;
        return *this;
    }

    ModInt& operator*=(const ModInt& other) {
        v = (int)((int64_t)v * other.v % MOD);
        return *this;
    }

    static ModInt pow(ModInt a, long long e) {
        ModInt res = 1;
        while (e > 0) {
            if (e & 1) res *= a;
            a *= a;
            e >>= 1;
        }
        return res;
    }

    static ModInt inv(ModInt a) {
        return pow(a, MOD - 2);
    }

    ModInt& operator/=(const ModInt& other) {
        return *this *= inv(other);
    }

    friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
};
