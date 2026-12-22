#include <bits/stdc++.h>

using namespace std;

short q;

string s,t;

signed main(int argc, char *argv[]) {
    short qo;
    cin>>q;
    for(;q--;){
        cin >> argc;
        int ilosc[26] = {};
        for(int i=0;i<26;i++)
        ;
        cin >> s >> t;
        for(auto&it:s) ++ilosc[it-'a'];
        vector<int>ilosc2 = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        sort(s.begin(),s.end());
        sort(t.begin(), t.end());
        for(auto& it: t) --ilosc[it-'a'];
        for(int i=0;i<argc;i++){
            if(s[i] == t[i]) qo++;
        }
        cout << ((s == t)? "yEs\n" : "nO\n");
    }
    return 0;
}