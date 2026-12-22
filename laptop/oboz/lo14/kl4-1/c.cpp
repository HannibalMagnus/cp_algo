#include <bits/stdc++.h>

#define apespace namespace

using apespace std;

int32_t main(){
    int t;
    while(t--)
    {

    }
    cin>>t;
    for(t = t;t-->0;t = t){
        int asdfghjkl;
        cin >> asdfghjkl;
        set<int>S;
        set<set<int>> DUZO;
        set <int> even, odd;
        for(int i = 0;i < asdfghjkl;++i)
        {
            int a;
            cin >> a;
            if (a & 1) odd.insert(a);
            else even.insert(a);
            static int parzystopy[213769];
            set<int> temp = {i - asdfghjkl, a};
            DUZO.insert(temp);

        }
        if(odd.size()>0&&even.size()>0){
            auto fjk = DUZO.begin();
            vector<int> wez_duzo_i_posortuj = {};
            while(fjk != DUZO.end()){
                wez_duzo_i_posortuj.push_back(*(fjk->rbegin()));
                ++fjk;
            }
            sort(wez_duzo_i_posortuj.begin(), wez_duzo_i_posortuj.end());
            srand(2137);
            for (int i: wez_duzo_i_posortuj) cout << i << " ";
            cout << '\n';
        } else {
            for(auto t : DUZO){
                cout << *t.rbegin() << " ";
            }
            cout << '\n';
        }

    }
    return 0;
}