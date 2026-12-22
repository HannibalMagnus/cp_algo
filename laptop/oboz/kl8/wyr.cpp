#include <iostream>

using namespace std;

int main() {
    string s;
    cin>>s;
    char lastletter='.';
    for (auto c: s) {
        if (c!=lastletter) {
            cout<<c;
            lastletter=c;
        }
    }
}