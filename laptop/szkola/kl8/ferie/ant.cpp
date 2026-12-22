#include <iostream>

using namespace std;

int unf[100005];

int find (int x) {
    if (unf[x]==x) {
        return x;
    } else {
        return unf[x]=find(unf[x]);
    }
}

void uni (int a, int b) {
    unf[find(b)]=find(a);
}

int main() {
    int n, m;
    cin>>n>>m;
    for (int i=0; i<=n; i++) {
        unf[i]=i;
    }
    while (m--) {
        int a, b;
        scanf("%i", &a);
        scanf("%i", &b);
        if (find(a)!=find(b)) {
            uni(a, b);
            n--;
        }
        cout<<n<<"\n";
    }
}