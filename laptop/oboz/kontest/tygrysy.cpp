#include <iostream>
#include <vector>
#include <queue>

struct Tiger{
    int size;
    int k;
    friend bool operator<(const Tiger a, const Tiger b){
    return a.size<b.size;
    }
};



using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    vector <priority_queue <int>> CagesSize(1);
    vector <priority_queue <Tiger>> CagesK(1);

    int n;
    cin>>n;

    Tiger tigers[n];
    for (int i = 0; i < n; i++) {
        cin>>tigers[i].size>>tigers[i].k;
    }
    
    for(int i=0; i<n; i++){
        for(int currentVector=0; currentVector<CagesSize.size(); currentVector++){
            int smallest = CagesSize[currentVector].top()*-1;
            int minSize = CagesK[currentVector].top().size/CagesK[currentVector].top().k;
            if(smallest>tigers[i].size/tigers[i].k&&tigers[i].size>minSize){
                CagesSize[currentVector].push(tigers[i].size*-1);
                Tiger tiger = {tigers[i].size,tigers[i].k};
                CagesK[currentVector].push(tiger);
                currentVector=n;
            }
        }
    }
    cout<<CagesSize.size();
    return 0;
}