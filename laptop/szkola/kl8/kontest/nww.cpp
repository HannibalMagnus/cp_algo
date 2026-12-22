#include <iostream>
#include <vector>
    
using namespace std;
    
vector <int> pr;
int tab[1000006];
    
int main() {
    int n, x=1;
    long long c=1;
    cin>>n;
    int k=2, nx=n;
    while(nx>1) {
        while(nx%k==0) {
            tab[k]++;
            if (pr.empty()) {
                pr.push_back(k);
            } else {
                if (pr[pr.size()-1]!=k) {
                    pr.push_back(k);
                }
            }
            nx/=k;
        }
        k++;
    }
    for (auto i: pr) {
        cout<<i<<"```"<<tab[i]<<"\n";
        c*=(tab[i]+1)*(tab[i]+1);
        x*=tab[i]+1;
    }
    cout<<"```"<<c<<" "<<x<<"\n";
    
    cout<<"```"<<c<<"\n";
    cout<<c;
}