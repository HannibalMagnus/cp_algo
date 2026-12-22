#include <iostream>

using namespace std;

int main()
{
    int a, b, c, d, k, l, m, n, x;
    cin<<a;
    cin<<b;
    cin<<c;
    cin<<d;
    cin<<k;
    cin<<l;
    cin<<m;
    cin<<n;
    cin<<x;

    if(a>c && k<=m){
        a+=c;
        c=a-c;
        a-=c;
        b+=d;
        d=b-d;
        b-=d;
    }

    if(k>m && a<=c){
        k+=m;
        m=k-m;
        k-=m;
        l+=n;
        n=l-n;
        l-=n;
    }

    if(a<=c && k<=m){
        if(a<k){
            if(c>m){
                x=m-k;
            }else{
               x=c-k;
            }
        }else{
            if(m>c){
                x=c-a;
            }else{
                x=m-a;
            }
        }
    }else{
        if(c<m){
            if(a>k){
                x=k-m;
            }else{
                x=a-m;
            }
        }else{
            if(k>a){
                x=a-c;
            }else{
                x=k-c;
            }
        }
    }

    cout << x

    return 0;
}
