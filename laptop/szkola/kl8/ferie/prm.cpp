#include <iostream>

using namespace std;

bool st[1000009];

void generate() {
    st[0]=st[1]=true;
    for (int i=2; i<=1000005/2; i++) {
        if (!st[i]) {
            for (int p=i*2; p<1000005; p+=i) {
                st[p]=true;
            }
        }
    }
}

int main() {
    generate();
    int n;
    cin>>n;
    
    while (n--) {
        int a;
        cin>>a;
        if (!st[a]) {
            cout<<"YES\n";
        } else {
            cout<<"NO\n";
        }
    }

    return 0;
}