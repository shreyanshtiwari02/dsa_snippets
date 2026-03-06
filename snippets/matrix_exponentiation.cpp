#include <vector>
using namespace std;

template <class T>
struct Matrix {
    int n, m;
    vector<vector<T>> a;

    Matrix() = default;
    Matrix(int n_, int m_, T val = 0) : n(n_), m(m_), a(n_, vector<T>(m_, val)) {}

    static Matrix identity(int n) {
        Matrix res(n, n);
        for (int i = 0; i < n; i++) res.a[i][i] = 1;
        return res;
    }

    Matrix operator*(const Matrix& other) const {
        Matrix res(n, other.m, 0);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                for (int j = 0; j < other.m; j++) {
                    res.a[i][j] += a[i][k] * other.a[k][j];
                }
            }
        }
        return res;
    }
};

template <class T>
Matrix<T> mat_pow(Matrix<T> base, long long exp) {
    Matrix<T> res = Matrix<T>::identity(base.n);
    while (exp > 0) {
        if (exp & 1) res = res * base;
        base = base * base;
        exp >>= 1;
    }
    return res;
}
