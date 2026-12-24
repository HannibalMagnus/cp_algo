// generatorka testow do zadania Hanoj
// autor Piotr Guzinski
// zlozonosc czasowa O(n)
// zlozonosc pamieciowa O(n)

#include <bits/stdc++.h>
#define F(i, a, b) for(int i = (int)a; i <= (int)b; i++)
#define pii pair<int,int>
#define f first
#define s second
#define be(x) x.begin(), x.end()
#define V vector 
#define pb push_back
using namespace std;

const int maxm = 109; // sugeruje zmniejszyc maksymalne m dla mniejszych testow w celu poprawienia wydajnosci
V<int> stos[maxm];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    srand(getpid()); // ustawiam seed na proces id

    const int m = 20;
    const int n = 30;
    
    cout << n << " " << m << "\n";


    F(i, 1, n){
        // losujemy na ktory stos trafi i-ty klocek
        int ind = rand() % m + 1;
        stos[ind].pb(i);
    }


    // wypisujemy stosy
    F(i, 1, m){
        cout << stos[i].size() << " ";
        for(auto x : stos[i]){
            cout << x << " ";
        }
        cout <<"\n";
    }
}