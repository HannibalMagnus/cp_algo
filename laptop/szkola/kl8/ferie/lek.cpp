#include <iostream>

using namespace std;

int md;

int mult(int a, int b) {
    if (b==0) {
        return 0;
    }
    if (b==1) {
        return a%md;
    }
    int c=mult(a, b/2)%md;
    if (b%2==0) {
        return (c+c)%md;
    }
    return (c+c+a)%md;
}

int exp(int a, int b) {
    if (b==0) {
        return 1;
    }
    if (b==1) {
        return a%md;
    }
    int c=exp(a, b/2)%md;
    if (b%2==0) {
        return mult(c, c);
    }
    return mult(c, mult(c, a));
}

int main() {
    int a, b;
    cin>>a>>b;
    md=b;
    if (exp(a, b-1)==1) {
        cout<<"TAK";
    } else {
        cout<<"NIESTETY";
    }
}