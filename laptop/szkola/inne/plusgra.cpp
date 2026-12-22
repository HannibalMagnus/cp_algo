#include <iostream>

using namespace std;

int main(){
    int a, b, c, n, s=0;
    cin>>a>>b>>c>>n;

    for (int i = 0; i < n; i++)
    {
        if(a>b){
            if (a>c){
                s+=a;
                if(a>1){
                    a--;
                }else{
                    a=0;
                }
            }else{
                s+=c;
                if(c>1){
                    c--;
                }else{
                    c=0;
                }
            }
            
        }else{
            if(b>c){
                s+=b;
                if(b>1){
                    b--;
                }else{
                    b=0;
                }
            }else{
                s+=c;
                if(c>1){
                    c--;
                }else{
                    c=0;
                }
            }
        }
    }

    cout<<s;    

    return 0;
}