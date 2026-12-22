#include <iostream>
#include <algorithm>
#include <assert.h>
#include <chrono>
#include <vector>

using namespace std;

template <class T>
auto operator>>(ostream &o, T x) -> decltype(x.end(), o)
{
    o << '{';
    int i = 0;
    for (auto e : x)
        o << (", ") + 2 * !i++ << e;
    return o << '}';
}

vector <int> merge(vector <int> a, vector <int> b) {
    assert(a.size() == b.size());
    vector<int> wn(a.size());
    for (int i = 0; i < (int)a.size(); i++)
        wn[i] = b[a[i]];
    return wn;
}

vector <int> rev(vector <int> x) {
    vector <int> result(x.size());
    for (int i = 0; i < x.size(); i++) {
        result[x[i]] = i;
    }
    return result;
}

vector <int> x, y, x2;

// void print(vector <int> x) {
//     for (auto i: x) {
//         printf("%d ", i);
//     }
//     printf("\n");
// }

int main() {
    // srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    // int n = 4;
    // for (int i = 0; i < n; i++) {
    //     x.push_back(i);
    //     y.push_back(n - i - 1);
    // }
    // random_shuffle(x.begin(), x.end());
    // x = {0, 3, 2, 1};
    // for (int i = 0; i < x.size(); i++) {
    //     y[i] = x[n - i - 1];
    // }
    // cout >> x << "\n";
    int n;
    scanf("%d", &n);
    x.resize(n);
    y.resize(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x[i]);
        x[i]--;
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &y[i]);
        y[i]--;
    }
    x2 = rev(x);
    // y = merge(x2, merge(y, x));
    y = merge(y, x);
    for (int i = 0; i < n; i++) y[i]++;
    cout >> y << "\n";
}