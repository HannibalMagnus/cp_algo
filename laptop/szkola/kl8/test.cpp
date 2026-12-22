#include <iostream>

using namespace std;

string oxy[1500];
string co2[1500];

int main(){
    string s;
    for (int i=0; i<1500; i++) {
        cin>>oxy[i];
        co2[i]=oxy[i];
    }
    for (int i=0; i<12; i++) {
        int zero=0, one=0;
        for (auto o: oxy) {
            if(o!="-1") {
                if (o[i]=='0') {
                    zero++;
                } else {
                    one++;
                }
            }
        }
        if (one > zero) {
            for (auto o: oxy) {
                if (o!="-1"&&o[i]=='0') {
                    o="-1";
                }
            }
        }
    }
    int mult=1;
    for (int i=0; i<12; i++) {
        mult*=2;
    }
    
}