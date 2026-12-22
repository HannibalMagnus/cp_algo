#include <bits/stdc++.h>
#define mod 1000000007
typedef long long ll;
std::pair<std::pair<int, int>, std::pair<int, int> > m1 = {{1, 0}, {0, 1}};

using namespace std;

struct matrix {
    ll m[2][2];
    matrix(int a = 0, int b = 0, int c = 0, int d = 0) {
        m[0][0] = a;
        m[0][1] = b;
        m[1][0] = c;
        m[1][1] = d;
    }
    matrix operator*(matrix &b) {
        matrix temp;
        temp.m[0][0] = (m[0][0] * b.m[0][0] + m[0][1] * b.m[1][0]) % mod;
        temp.m[0][1] = (m[0][0] * b.m[0][1] + m[0][1] * b.m[1][1]) % mod;
        temp.m[1][0] = (m[1][0] * b.m[0][0] + m[1][1] * b.m[1][0]) % mod;
        temp.m[1][1] = (m[1][0] * b.m[0][1] + m[1][1] * b.m[1][1]) % mod;
        return temp;
    }
    void operator*=(matrix &a) {
        *this = *this * a;
    }
    void operator=(pair<pair<int, int>, pair<int, int>> &a) {
        m[0][0] = a.first.first;
        m[0][1] = a.first.second;
        m[1][0] = a.second.first;
        m[1][1] = a.second.second;
    }
    void operator=(pair<int, int> &a) {
        m[0][0] = a.first;
        m[0][1] = a.second;
    }
};

ll arr[1000006];

matrix normal[1000006], rev[1000006];

void generate_matrices(int n) {
    normal[0] = m1;
    for (int i = 1; i <= n; i++) {
        normal[i] = normal[i - 1];
        matrix x(arr[i], 1, 1, 0);
        normal[i] *= x;
    }
}

void generate_rev_matrices(int n) {
    rev[0] = m1;
    for (int i = 1; i <= n; i++) {
        rev[i] = matrix(-arr[i], 1, 1, 0);
        rev[i] *= rev[i - 1];
    }
}

void reverse(int *l, int *r, int n) {
    int temp_r = n - *l + 1;
    *l = n - *r + 1;
    *r = temp_r;
}

pair <int, int> ask(int l, int r, int n) {
    reverse(&l, &r, n);
    matrix start(1, 0);
    start *= normal[r];
    start *= rev[l - 1];
    return {start.m[0][0], start.m[0][1]};
}

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = n; i > 0; i--) scanf("%d", &arr[i]);
    generate_matrices(n);
    generate_rev_matrices(n);
    while (q--) {
        int l, r;
        auto x = ask(l, r, n);
        printf("%d %d\n", x.first, x.second);
    }
}