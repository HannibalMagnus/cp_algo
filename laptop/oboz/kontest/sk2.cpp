#include <iostream>

using namespace std;

int main() {
    int t;
    cin>>t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        if (n==k) {
            cout << "YES\n";
            while (k--) {
                cout << "1 ";
            }
            cout<<"\n";
        } else if (n%2==0) {
            if (n<k||(k%2==1&&n<k*2)) {
                cout << "NO\n";
            } else {
                if (k%2==0) {
                    cout << "YES\n";
                    for (int i=1; i<k; i++) {
                        cout<<"1 ";
                    }
                    cout << n-k+1 << "\n";
                } else {
                    cout << "YES\n";
                    for (int i=1; i<k; i++) {
                        cout<<"2 ";
                    }
                    cout << n-k*2+2 << "\n";
                }
            }
        } else {
            if (k%2==0||k>n) {
                cout << "NO\n";
            } else {
                cout << "YES\n";
                for (int i=1; i<k; i++) {
                    cout << "1 ";
                }
                cout << n-k+1 << "\n";
            }
        }
    }
}