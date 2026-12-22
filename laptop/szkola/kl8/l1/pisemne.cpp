#include <iostream>

using namespace std;
using num=int;

int toNumber(char c){
    return c-48;
}
char toChar(int n){
    return (char)(48+n);
}

string add(string a, string b){
    if(a.length()<b.length()){
        swap(a, b);
    }
    int t[a.length()+1];
    for(int i=0; i<a.length()+1; i++){
        t[i]=0;
    }
    int n=a.length(), m=b.length();
    while(n--){
        m--;
        if(m>=0){
            int w=toNumber(a[n])+toNumber(b[m]);
            if(w<10){
                t[n+1]+=w;
            }else{
                t[n]=1;
                t[n+1]+=w-10;
            }
        }else{
            t[n+1]+=toNumber(a[n]);
        }
    }
    string s;
    if(t[0]!=0){
        s+=toChar(t[0]);
    }
    for(int i=1; i<=n; i++){
        s+=toChar(t[i]);
    }
    return s;
}

// string mult(string a, string b){
//     if(a.length()<b.length()){
//         swap(a, b);
//     }
    
//     int n=a.length(), m=b.length();
//     while(n--){
//         for(int i=m-1; i>=0; i++){

//         }
//     }
//     string s;
    
//     return s;
// }

int main(){
    cout << add("39578","27984") << " " << 39578 + 27984;
}
