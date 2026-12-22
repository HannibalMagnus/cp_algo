#include <iostream>

using namespace std;

pair <int, int> l[100000];
int n;

bool find(int i, int j){
    int lasti=i;
    i=l[i].first;
    while(lasti!=i){
        lasti=i;
        i=l[i].first;
    }
    int lastj=j;
    j=l[j].first;
    while(lastj!=j){
        lastj=j;
        j=l[j].first;
    }
    if(lasti==lastj){
        return true;
    }
    return false;
}

void merge(int i, int j, int k){
    int lasti=i;
    i=l[i].first;
    while(lasti!=i){
        lasti=i;
        i=l[i].first;
    }
    int lastj=j;
    j=l[j].first;
    while(lastj!=j){
        lastj=j;
        j=l[j].first;
    }
    l[j].first=i;
    l[j].second=-k;
}

int lama(){
    int m;
    cin>>n>>m;
    if(n==m==0){
        return -1;
    }
    for(int i=0; i<n; i++){
        l[i].first=i;
    }

}