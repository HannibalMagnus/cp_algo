#include <iostream>

using namespace std;
using num=int;

num tab[1000];
num st[11005];

void write (num x) {
    if (x<=0) {
        return;
    }
    cout<<st[x]<<" ";
    write(x-st[x]);
    return;
}

int main() {
    st[0]=1;
    num n, s;
    cin>>n;
    for (num i=0; i<n; i++) {
        cin>>tab[i];
    }
    cin>>s;
    for (num i=0; i<s-1; i++) {
        if (st[i]>0) {
            for (num j=0; j<n; j++) {
                st[i+tab[j]]=tab[j];
            }
        }
    }
    if (st[s]) {
        cout<<"TAK\n";
        write(s);
    } else {
        cout<<"NIE";
    }
}

