#include <iostream>

using namespace std;
using num=int;

bool tab[1000005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    num n, m, k;
    cin>>n>>m>>k;
    tab[k]=true;

    while (m--)
    {
        num a, b;
        cin>>a>>b;
        if(tab[a])
        {
            tab[b]=true;
        }
        else if (tab[b])
        {
            tab[a]=true;
        }
    }

    for (num i = 1; i <= n; ++i)
    {
        if(tab[i])
        {
            cout<<"TAK\n";
        }
        else
        {
            cout<<"NIE\n";
        }
        
    }
    
    return 0;
}