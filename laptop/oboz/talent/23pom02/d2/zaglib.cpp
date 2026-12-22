#include <bits/stdc++.h>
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

namespace
{
    void die(string error)
    {
        cout << error << '\n';
        exit(0);
    }
    vector<vector<int>> rozwPerm;
    void exitPeacefully()
    {
        cout << "OK, podane permutacje:\n";
        for (auto i : rozwPerm)
            cout >> i << '\n';
        exit(0);
    }
    vector<int> perm, perm1;
    vector<int> zloz(vector<int> a, vector<int> b)
    {
        vector<int> wn(a.size());
        for (int i = 0; i < (int)a.size(); i++)
            wn[i] = b[a[i]];
        return wn;
    }
}

vector<int> zapytaj(vector<int> z)
{
    if (z.size() != perm.size())
        die("Złe zapytanie!");
    vector<int> cp = z;
    sort(cp.begin(), cp.end());
    for (int i = 0; i < (int)perm.size(); i++)
    {
        if (cp[i] != i + 1)
            die("Złe zapytanie!");
        z[i]--;
    }
    vector<int> wyn = zloz(perm1, zloz(z, perm));
    for (auto &i : wyn)
        i++;

    return wyn;
}

int main()
{
    ios_base::sync_with_stdio(0);
    int t, n;
    cin >> t;
    while (t--)
    {
        cin >> n;
        perm = vector<int>(n);
        perm1 = vector<int>(n);
        for (int i = 0; i < n; i++)
        {
            cin >> perm[i];
            perm1[perm[i]] = i;
        }
        rozwPerm.push_back(znajdz(n));
    }
    exitPeacefully();
}