#include <iostream>

using namespace std;

int main(){
    int xa, ya, xb, yb, xc, yc;
    cin>>xa>>ya>>xb>>yb>>xc>>yc;

    int pole = (xb-xa)*(yc-ya)-(yb-ya)*(xc-xa);

    if(pole<0){
        pole*=-1;
    }

    if((pole/2)*2!=pole){
        pole/=2;
        cout<<pole<<".5";
    }else{
        pole/=2;
        cout<<pole<<".0";
    }

    return 0;
}