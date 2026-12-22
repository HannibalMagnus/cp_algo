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
        if ((int)x.size() == size)
         for (int i = 0; i < size; i++)
         if ((int)x[i].size() == size)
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

auto operator<(ostream &o, matrix x) -> decltype(o) {
    for (int i = 0; i < x.size; i++) {
        for (int j = 0; j < x.size; j++)
         o << (", ") + 2 * !j << x.val[i][j];
        o << "\n";
    }
    o << "\n";
    return o;
}

template <class T>
T pow(T a, ll b) {
    if (b == 1) return a;
    T c = pow(a, b / 2);
    if (b % 2 == 0) return c * c;
    else return c * c * a;
}

matrix start(8, {
{0, 1, 0, 1, 0, 0, 0, 3},
{1, 0, 0, 0, 2, 0, 1, 0},
{0, 0, 0, 0, 0, 1, 0, 0},
{1, 0, 0, 0, 1, 0, 2, 0},
{0, 1, 0, 0, 0, 0, 0, 1},
{0, 0, 1, 0, 0, 0, 0, 0},
{0, 0, 0, 1, 0, 0, 0, 1},
{1, 0, 0, 0, 0, 0, 0, 0}});

int domination(ll n) {
    matrix x = pow(start, n);
    cerr < x;
    return x.val[0][0];
}

int main() {
    ll n;
    scanf("%lld", &n);
    printf("%d\n", domination(2 * n));
}