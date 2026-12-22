#include <iostream>
#include <functional>
#include <queue>
#include <set>

using namespace std;

int brute(int n, int T[]){
    int visited[n];
    priority_queue <int> done;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            visited[i]=0;
        }
        int index = i;
        int counter = 0;
        while(visited[index]!=1){
            counter += index;
            visited[index]=1;
            index=T[index]-1;
        }
        done.push(counter);
    }
    cout<<done.top();
    return 0;
}

int oneSlide(int n, int T[]){
    priority_queue <int> Score;
    int count = 0, last = 0;
    for(int i=0; i<n; i++){
        if(T[i]==last){
            Score.push(count);
            count=0;
        }else{
            count+=i;
        }
        last=T[i];
    }
    cout<<Score.top();
    return 0;
}

int tDiffrent(int n, int T[]){
    priority_queue <int> Scores;
    int done[n];
    for(int i=0; i<n; i++){
        done[i]=0;
    }
    for(int i=0; i<n; i++){
        if(done[i]=1){
            int index = i, count=0;
            while(done[index]!=1){
                count+=index;
                done[index]=1;
                index=T[index];
            }
            Scores.push(count);
        }
    }
    cout<<Scores.top();
    return 0;
}

int main(){
    int n;
    cin>>n;
    int T[n];
    set <int> Ti;
    for (auto t: T)
    {
        cin>>t;
        Ti.insert(t);
    }

    if(Ti.size()==n){
        tDiffrent(n, T);
    }else if (n<=1000)
    {
        brute(n, T);
    }else{
        oneSlide(n, T);
    }
    

    return 0;
}