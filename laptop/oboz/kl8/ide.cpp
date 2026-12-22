#include <iostream>

using namespace std;

const int base = 1<<20;
int t[base<<1];
int id[1000006];
int n;

int comp(int a, int b) {
    if (b<n&&id[b]<id[a]) {
        return b;
    } else {
        return a;
    }
}

void point(int v) {
    v+=base;
    t[v]=v-base;
    v/=2;
    while (v>0) {
        t[v]=comp(t[v*2], t[v*2+1]);
        v/=2;
    }
}

int interval(int a, int b) {
    int scr=comp(a, b);
    a+=base;
    b+=base;
    while (a<=b) {
        if (a%2==1) {
            scr=comp(t[a],scr);
        }
        if (b%2==0) {
            scr=comp(t[b],scr);
        }
        a=(a+1)/2;
        b=(b-1)/2;
    }
    return scr;
}

int main() {
    int n, k;
    cin>>n>>k;
    for (int i=0; i<n; i++) {
        cin>>id[i];
        point(i);
    }
    int end=n-k, beg=0;
    for (int i=0; i<k; i++) {
        // int a = interval(beg, end);
        // beg=a+1;
        // end++;
        // cout<<id[a]<<" ";
        int a, b;
        cin>>a>>b;
        cout<<interval(a, b);
    }
}