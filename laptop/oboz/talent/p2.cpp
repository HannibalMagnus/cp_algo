#include <iostream>
#include <queue>

using namespace std;
using num=int;

bool tab[100005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    num n, m, k, c=0;
    cin>>n>>m>>k;
    num kk[k];
    priority_queue <pair<num, num>> q;

    for (num i = 0; i < k; ++i)
    {
        cin>>kk[i];
        cout<<"wczytano\n";
    }
    

    for (num i = 0; i < k; ++i)
    {
        if(!tab[kk[i]]){
            cout<<"trzeba podać\n";
            c++;
            if(!(q.size()<m)){
                cout<<"trzeba coś usunąć\n";
                tab[q.top().second]=false;
                cout<<"usunięto "<<q.top().second<<"\n";
                q.pop();
            }
            tab[kk[i]]=true;
            num l=k+1;
            for(num j=i+1; i<k; ++i)
            {
                if(kk[j]==kk[i]){
                    l=j;
                }
            }
            cout<<"samochodzik będzie potem na pozycji "<<l+1<<"\n";
            q.push({l,kk[i]});
        }
    }
    cout<<"zakończono\n";
    
    cout<<c;
}