#include <iostream>
#include <vector>
#define mod 1'000'000'007
typedef long long ll;

using namespace std;

struct matrix {
    int size;
    vector <vector <ll> > val;
    matrix(int set_size = 1, vector <vector <ll> > x = {}) {
        size = set_size;
        val.resize(size);
        for (int i = 0; i < size; i++) val[i].resize(size);
        if (x.size() == size)
         for (int i = 0; i < size; i++)
         if (x[i].size() == size)
         for (int j = 0; j < size; j++)
         val[i][j] = x[i][j];
    }
    void clear() {
        for (int i = 0; i < size; i++)
         for (int j = 0; j < size; j++)
         val[i][j] = 0;
    }
    matrix operator*(matrix x) {
        matrix result(size);
        result.clear();
        for (int k = 0; k < size; k++)
         for (int i = 0; i < size; i++)
         for (int j = 0; j < size; j++) {
            result.val[i][j] += val[i][k] * x.val[k][j];
            result.val[i][j] %= mod;
        }
        return result;
    }
};

template <class T>
T pow(T a, ll b) {
    if (b == 1) return a;
    T c = pow(a, b / 2);
    if (b % 2 == 0) return c * c;
    else return c * c * a;
}

ll fib(ll n) {
    if (n == 0) return 1;
    matrix start(2, {{1, 1}, {1, 0}});
    return pow(start, n).val[0][0];
}

int main() {
    ll n;
    scanf("%lld", &n);
    printf("%lld\n", (fib(n + 2) - 1) % mod);
}