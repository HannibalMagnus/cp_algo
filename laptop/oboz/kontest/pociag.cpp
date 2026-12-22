#include <iostream>
#include <vector>

using namespace std;

int main(){
    int n, o=0;
    cin>>n;
    vector <int> w(n),m(n);
    for (int i = 0; i < n; i++)
    {
        cin>>w[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin>>m[i];
    }

    while (w.size()>0)
    {
        for(int i=0; i<5; i++){
            if(i==1&&w.size()>0) o++;
            if(w.back()==m[i]){
                w.pop_back();
            }
        }
    }
    
    cout<<o;

    return 0;
}