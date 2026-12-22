#include <bits/stdc++.h>
#include "jez.h"
using namespace std;

namespace
{
    bool isAsked = 1;
    int validTests = 0, currentAnws;
    vector<pair<int, vector<int>>> tests;
    void die(string error)
    {
        cout << error << '\n';
        exit(0);
    }
    void makeTest(int t)
    {
        isAsked = 0;
        currentAnws = tests[t].first;
        zgadnij(tests[t].second);
    }
}

int jezyk(int l)
{
    if (isAsked)
        die("Niepoprawne zapytanie");
    isAsked = 1;
    if (currentAnws == l)
        validTests++;
    return currentAnws;
}

int main()
{
    ios_base::sync_with_stdio(0);

    int t = 10000;
    int it = 0;
    map<string, int> lan;

    for (int i = 0; i < t; i++)
    {
        string l;
        cin >> l;
        if (lan.count(l) == 0)
            lan[l] = it++;
        vector<int> let(100);
        for (int j = 0; j < 100; j++)
            cin >> let[j];
        tests.push_back({lan[l], let});
    }
    for (int i = 0; i < t; i++)
        makeTest(i);
    cout << "OK, poprawnie " << validTests << " z 10000\n";
}