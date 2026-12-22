#include <iostream>
#include <algorithm>
#include <map>

using namespace std;

int tab[1000006];
int srt[1000006];
map <int, int> where;

void cycle(int x) {
    if (srt[x]==1000000009) {
        return;
    }
    int v=where[srt[x]];
    srt[x]=1000000009;
    cycle(v);
    return;
}

int main() {
    int n, c=0;
    cin>>n;
    for (int i=0; i<n; i++) {
        cin>>tab[i];
        srt[i]=tab[i];
        where[tab[i]]=i;
    }
    sort(srt, srt+n);
    for (int i=0; i<n; i++) {
        if (srt[i]<1000000009) {
            cycle(i);
            c++;
        }
    }
    cout<<c;
}