#include <iostream>
#include <ctime>

using namespace std;

int main(int argc, char* argv[]) {
    int s=0;
    s = atoi(argv[1]);
    srand(s+time(NULL));
    int n = rand()%5+5;
    int m = rand()%5+5;
    cout<<n<<" "<<m<<"\n";
    for (int i=0; i<n; i++) {
        cout<<rand()%2<<" ";
    }
    cout<<"\n";
    for (int i=0; i<m; i++) {
        cout<<rand()%2<<" ";
    }
    return 0;
}