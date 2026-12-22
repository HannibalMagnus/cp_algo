#include <iostream>
#include <assert.h>
#include <algorithm>
#include <vector>
#include "zag.h"

using namespace std;

template <class T>
auto operator>>(ostream &o, T x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (auto e : x)
        o << (", ") + 2 * !i++ << e;
    return o << '}';
}

vector<int> merge(vector<int> a, vector<int> b) {
    assert(a.size() == b.size());
    vector<int> wn(a.size());
    for (int i = 0; i < (int)a.size(); i++) wn[i] = b[a[i]];
    return wn;
}

vector <int> rev(vector <int> x) {
    vector <int> result(x.size());
    for (int i = 0; i < x.size(); i++) {
        result[x[i]] = i;
    }
    return result;
}

void cycle(vector <int> &x) {
    for (int i = 1; i < x.size(); i++) swap(x[i - 1], x[i]);
}

vector <int> znajdz(int n) {
    vector <int> perm1, a, a0;
    perm1.push_back(n);
    for (int i = 1; i < n; i++) {
        perm1.push_back(i);
    }
    a = zapytaj(perm1);
    // reverse(a.begin(), a.end());
    a0 = a;
    vector <int> to_cycle(n);
    for (int i = 0; i < n; i++) {
        to_cycle[i] = a0[0];
        a0 = merge(a0, a);
    }
    vector <int> perm2, scr;
    perm2.push_back(2);
    perm2.push_back(1);
    for (int i = 3; i <= n; i++) {
        perm2.push_back(i);
    }
    scr = zapytaj(perm2);
    while (true) {
        cerr << "'";
        if (merge(rev(to_cycle), merge(perm2, to_cycle)) == scr) {
            return to_cycle;
        }
        cycle(to_cycle);
    }
}