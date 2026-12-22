#include <bits/stdc++.h>
#include "rob.h"
using namespace std;

void error(string msg)
{
    cout << msg << '\n';
    exit(0);
}
namespace
{
    int n, query_c = 0;
    int A[1002], pos[1002];
    bool f[1002];
    bool answered = false;
}

int zapytaj(const vector<bool> &M)
{
    if (query_c == 200000)
        error("Przekroczono limit zapytań");
    if (int(M.size()) != n)
        error("Zła wielkość podanego wektora [zapytanie]");

    bool all_zero = true;
    for (int i = 0; i < n; i++)
    {
        if (M[i] == 1)
            all_zero = false;
    }
    if (all_zero)
        error("Wszystkie roboty odznaczone");

    memset(f, 0, sizeof(f));
    for (int i = 0; i < n; i++)
        if (M[i])
            f[pos[i + 1]] = true;
    bool las = false;
    int r = 0;
    for (int i = 0; i < n; i++)
    {
        if (las == false && f[i] == true)
            r++;
        las = f[i];
    }
    query_c++;
    return r;
}
void odpowiedz(const vector<int> &res)
{
    bool f1 = true, f2 = true;
    if (int(res.size()) != n)
        error("Zła wielkość podanego wektora [opdowiedź]");
    if (answered)
        error("Program udzielił już odpowiedzi");

    answered = true;
    memset(f, 0, sizeof(f));
    for (int i = 0; i < n; i++)
    {
        if (res[i] <= 0 || res[i] > n)
            error("Zła wartość w wektorze");
        if (f[res[i]])
            error("Robot dwukrotnie występuje w odpowiedzi");
        f[res[i]] = true;
    }
    for (int i = 0; i < n; i++)
    {
        f1 &= A[i] == res[i];
        f2 &= A[i] == res[n - i - 1];
    }
    if (!f1 && !f2)
        error("Niepoprawna odpowiedź");
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
        pos[A[i]] = i;
    }

    rozwiaz(n);

    if (!answered)
        error("Program nie udzielił odpowiedzi");
    cout << "Poprawna odpowiedź w " << query_c << " zapytaniach\n";
    // cout << "OK";
}
