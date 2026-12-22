#include <iostream>

using namespace std;
using num=int;

num zm[1000];
num gm[1000];
pair<bool,num> st[11005];

int main() {
    st[0].first=true;
    num zn, gn, s;
    cin>>zn;
    for (num i=0; i<zn; i++) {
        cin>>zm[i];
    }
    cin>>gn;
    for (num i=0; i<gn; i++) {
        cin>>gm[i];
    }
    cin>>s;
    for (num i=0; i<s; i++) {
        if (st[i].first) {
            for (num j=0; j<zn; j++) {
                if (st[i+zm[j]].second<=st[i].second||st[i+zm[j]].first==false) {
                    st[i+zm[j]].first=true;
                    st[i+zm[j]].second=st[i].second;
                }
            }
            for (num j=0; j<gn; j++) {
                if (st[i+gm[j]].second<=st[i].second||st[i+gm[j]].first==false) {
                    st[i+gm[j]].first=true;
                    st[i+gm[j]].second=st[i].second+1;
                }
            }
        }
    }
    if (st[s].first) {
        cout<<st[s].second;
    } else {
        cout<<"NIE";
    }
}

