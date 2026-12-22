#include <bits/stdc++.h>
#include "roblib.h"
using namespace std;

inline void die(string msg, bool sendDie = true)
{
    cout << msg << '\n';
    exit(0);
}
namespace helper
{

    set<string> set_;
    bool wyslane = false;
    int n;
    vector<int> p;
    int z;
    int w;
}

bool check(const string &x)
{
    if ((int)x.length() != helper::n)
    {
        return false;
    }
    for (int i = 0; i < helper::n; i++)
    {
        if (x[i] != '0' && x[i] != '1')
        {
            return false;
        }
    }
    return true;
}

using namespace helper;

int main()
{
    cin >> n >> z >> w;
    p = vector<int>(n);
    for (int i = 0; i < n; i++)
    {
        cin >> p[i];
    }
    vector<int> answer = rozpoznaj(n, z, w);

    if ((int)answer.size() != n)
        die("Niepoprawny format");

    int ok = wyslane;
    for (int i = 0; i < n; i++)
    {
        if (answer[i] != p[i])
            ok = 0;
    }
    // for (auto i: answer) printf("%d ", i);
    // printf("\n");
    if (!ok)
        die("Zły wynik");
    die("OK.");
    return 0;
}

void zaprogramuj(string x) {
    if (z == 0)
        die("Za duzo");
    if (wyslane)
        die("Wyslane");
    if (!check(x)) {
        die("Nie można wykonać tego zapytania.");
    }
    z--;
    set_.insert(x);
}

bool sprawdz(string x)
{
    if (w == 0)
        die("Za duzo");
    if (!wyslane)
        die("Niewyslane");
    if (!check(x)) 
        die("Nie można wykonać tego zapytania, ");
    w--;
    return set_.count(x);
}

void wyslijRoboty()
{
    if (wyslane)
        die("Nie można wysłać robotów");
    wyslane = true;
    set<string> compiledSet;
    string compiledElement = string(n, ' ');
    for (set<string>::iterator it = set_.begin(); it != set_.end(); it++)
    {
        string s = *it;
        for (int i = 0; i < n; i++)
        {
            compiledElement[p[i]] = s[i];
        }
        compiledSet.insert(compiledElement);
    }
    set_ = compiledSet;
}
