#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    int n;
    cin>>n;

    vector <int> tab(n);
    for (int i=0; i<n; i++){
        cin >> tab[i];
    }

    int i=0, m=0, usuniencia=0;

    priority_queue <int> dousuniencia;

    while (m+1<=n){
        while (i-1<m){
            dousuniencia.push(tab[i]);
            i++;
        }
        int usuwany = dousuniencia.top();
        dousuniencia.pop();

        m += usuwany+1;
        usuniencia++;
    }
    cout<<usuniencia<<"\n";
}