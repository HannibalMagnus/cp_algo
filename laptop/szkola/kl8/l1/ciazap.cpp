#include <iostream>

using namespace std;
using num=int;

num tab[1000005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    num n, q;
    cin>>n>>q;
    for(num i=1; i<=n; i++)
    {
        num t;
        cin>>t;
        if(!tab[t])
        {
            tab[t]=i;
        }
    }

    while (q--)
    {
        num temp;
        cin>>temp;
        if(tab[temp])
        {
            cout<<tab[temp]<<"\n";
        }
        else
        {
            cout<<"NIE\n";
        }
    }
    

    return 0;
}