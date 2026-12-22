#include <iostream>
#include <vector>
#include "roblib.h"

using namespace std;

vector <int> v;

void div(int a, int b, int n) {
    if (a + 1 == b) return;
    string s;
    for (int i = 0; i < n; i++) {
        if (i < a || i >= b) s += '1';
        else s += '0';
    }
    for (int i = a; i < (a + b) / 2; i++) {
        s[i] = '1';
        zaprogramuj(s);
        s[i] = '0';
    }
    div(a, (a + b) / 2, n);
    div((a + b) / 2, b, n);
    return;
}

void find(vector <int> pos, int n, int a, int b) {
    string s;
    int ind = 0;
    for (int i = 0; i < n; i++) {
        while (pos[ind] < i) ind++;
        if (pos[ind] == i) s += '0';
        else s += '1';
    }
    if (pos.size() == 2) {
        s[pos[0]] = '1';
        if (sprawdz(s)) {
            v[a] = pos[0];
            v[a + 1] = pos[1];
        } else {
            v[a] = pos[1];
            v[a + 1] = pos[0];
        }
        s[pos[0]] = '0';
        return;
    } else {
        vector <int> va, vb;
        for (auto i: pos) {
            s[i] = '1';
            if (sprawdz(s)) va.push_back(i);
            else vb.push_back(i);
            s[i] = '0';
        }
        find(va, n, a, (a + b) / 2);
        find(vb, n, (a + b) / 2, b);
    }
}

vector <int> rozpoznaj(int n, int z, int w) {
    div(0, n, n);
    wyslijRoboty();
    for (int i = 0; i < n; i++) v.push_back(i);
    find(v, n, 0, n);
    return v;    
}