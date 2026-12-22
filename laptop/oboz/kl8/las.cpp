#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector <pair<int,int>> l;
int f[1000][1000];
int unifind[1000000];
int unisize[1000000];

int find(int x) {
    if (unifind[x]==x) {
        return x;
    }
    return unifind[x]=find(unifind[x]);
}

void uni(int a, int b) {
    if (find(a)!=find(b)) {
        unisize[find(b)]+=unisize[find(a)];
        unifind[find(a)]=unifind[find(b)];
    }
}

int main() {
    for (int i=0; i<1000000; i++) {
        unifind[i]=i;
        unisize[i]=1;
    }
    int n, d;
    cin>>n>>d;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            cin>>f[i][j];
            l.push_back({f[i][j], i*1000+j});
        }
    }
    sort(l.begin(), l.end());
    //cout<<"vector posortowany, teraz to:\n";
    //for (auto i: l) {
    //    cout<<i.first<<" "<<i.second<<"\n";
    //}
    
    for (auto i: l) {
        int val=i.first, x=i.second/1000, y=i.second%1000, pos=i.second;
        //cout<<"rozpatruje wartosc "<<val<<" na pozycji x: "<<x<<", y: "<<y<<"\n";
        if (f[x][y-1]<=val&&y>0) {
            //cout<<"zauwazono wartosc "<<f[x][y-1]<<" na pozycji x: "<<x<<", y: "<<y-1<<"\n";
            uni(pos, pos-1);
        }
        if (f[x+1][y]<=val&&x<n-1) {
            //cout<<"zauwazono wartosc "<<f[x+1][y]<<" na pozycji x: "<<x+1<<", y: "<<y<<"\n";
            uni(pos+1000, pos);
        }
        if (f[x-1][y]<=val&&x>0) {
            //cout<<"zauwazono wartosc "<<f[x-1][y]<<" na pozycji x: "<<x-1<<", y: "<<y<<"\n";
            uni(pos-1000, pos);
        }
        if (f[x][y+1]<=val&&y<n-1) {
            //cout<<"zauwazono wartosc "<<f[x][y+1]<<" na pozycji x: "<<x<<", y: "<<y+1<<"\n";
            uni(pos, pos+1);
        }
        if  (unisize[find(pos)]>=d) {
            cout<<val;
            return 0;
        }
    }
}