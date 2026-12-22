#include <iostream>

using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int l, r, a, x;
        cin >> l >> r >> a;
        if (r-l>=a||l%a-r%a>0||l%a==a-1||r%a==a-1) {
            x=r-r%a-1;
            if (r==x+a)
                x+=a;
        } else {
            x=r;
        }
        cout<<x/a+x%a;
    }
}