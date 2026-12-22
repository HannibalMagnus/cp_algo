#include <iostream>
#include <queue>

using namespace std;

priority_queue <int> pq;

int main() {
    int n, t=0, s=0, c=0;
    cin>>n;
    for (int i=0; i<n; i++) {
        int tm, dm;
        cin>>tm>>dm;
        pq.push(dm);
        s+=tm-t;
        t=tm;
        s-=dm;
        if (s<0) {
            c++;
            s+=pq.top();
            pq.pop();
        }
    }
    cout<<c;
}