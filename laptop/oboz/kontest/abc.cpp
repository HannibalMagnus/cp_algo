#include <iostream>
#include <queue>

using namespace std;

deque <int> dq;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, c=1;
        cin >> n;
        for (int i=0; i<n; i++) {
            int x;
            cin>>x;
            dq.push_back(x);
        }
        int a, b=0, al, bl=0;
        al=a=dq.front();
        dq.pop_front();
        while (!dq.empty()) {
            c++;
            b=0;
            while (b<=a||dq.empty()) {
                b+=dq.back();
            }
            bl+=b;
            if (!dq.empty()) {
                c++;
                a=0;
                while (a<=b||dq.empty()) {
                    a+=dq.front();
                    dq.pop_front();
                }
                al+=a;
            }
        }
        cout << c << " " << al << " " << bl << "\n";
    }
}