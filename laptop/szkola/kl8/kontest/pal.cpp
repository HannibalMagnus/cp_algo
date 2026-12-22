#include <iostream>
#include <queue>

using namespace std;

deque <pair <int, int>> q;

int main() {
    int l, n, b;
    cin>>l>>n>>b;
    q.push_back({0, 0});
    while (n--) {
        int d, c;
        cin>>d>>c;
        while (q.empty()&&q.front().second+b<d) {
            q.pop_front();
        }
        if (q.empty()) {
            cout<<-1;
            return 0;
        }
        int x=q.front().first+c;
        while (q.back().first>=x) {
            q.pop_back();
        }
        q.push_back({x, d});
    }
    int d=l, c=0;
    while (q.front().second+b<d) {
        q.pop_front();
    }
    int x=q.front().first+c;
    cout<<x;
}