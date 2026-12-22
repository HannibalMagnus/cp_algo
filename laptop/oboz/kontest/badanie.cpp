#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int k, zczytany=0;
    cin>>k;
    vector <int> zgloszeni;

    while(zczytany!=-1){
        cin>>zczytany;
        if(zczytany>0){
            zgloszeni.push_back(zczytany);
        }else if(zczytany==0){
            if(zgloszeni.size()<k){
                cout<<"NIE MA\n";
            }else{
                sort(zgloszeni.begin(),zgloszeni.end());
                cout<<zgloszeni[k-1]<<"\n";
                zgloszeni.erase(zgloszeni.begin()+k-1);
            }
        }
    }
}