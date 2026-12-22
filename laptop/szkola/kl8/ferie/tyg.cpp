#include <iostream>
#include <algorithm>

using namespace std;

pair <int, int> tab[1000006];

int main() {
    int n, c=0;
    cin>>n;
    for (int i=0; i<n; i++) {
        cin>>tab[i].first>>tab[i].second;
    }
    sort (tab, tab+n);
    for (int i=0; i<n; i++) {
        if (tab[i].first>0) {
            c++;
            for (int j=i+1; j<n; j++) {
                if (tab[j].first>0&&tab[j].first/tab[j].second<tab[i].first) {
                    tab[j].first=-1;
                }
            }
            tab[i].first=-1;
        }
    }
    cout<<c;
}