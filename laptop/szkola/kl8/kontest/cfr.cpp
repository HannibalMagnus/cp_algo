#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector <int> td, tt;

int dconvert(string s)
{
    int x=0, m=1;
    for (int i=s.size()-1; i>=0; i--) {
        if (s[i]=='1')
            x+=m;
        m*=2;
    }
    return x;
}

int tconvert(string s)
{
    int x=0, m=1;
    for (int i=s.size()-1; i>=0; i--) {
        if (s[i]=='1')
            x+=m;
        if (s[i]=='2')
            x+=2*m;
        m*=3;
    }
    return x;
}

int main()
{
    string sd, t;
    cin>>sd>>t;
    int d=dconvert(sd);
    for (int i=0; i<sd.size(); i++) {
        td.push_back(d^(1<<i));
    }
    for (int j=0; j<t.size(); j++) {
        if (t[j]=='0') {
            string ts=t;
            ts[j]='1';
            tt.push_back(tconvert(ts));
            ts[j]='2';
            tt.push_back(tconvert(ts));
        }
        if (t[j]=='1') {
            string ts=t;
            ts[j]='0';
            tt.push_back(tconvert(ts));
            ts[j]='2';
            tt.push_back(tconvert(ts));
        }
        if (t[j]=='2') {
            string ts=t;
            ts[j]='1';
            tt.push_back(tconvert(ts));
        }
    }
    sort(td.begin(), td.end());
    sort(tt.begin(), tt.end());
    int i=0, j=0;
    while (i<td.size()&&j<tt.size()) {
        if (td[i]==tt[j]) {
            cout<<td[i];
            return 0;
        } else if (td[i]>tt[j]) {
            j++;
        } else {
            i++;
        }
    }
    cout<<-1;
}