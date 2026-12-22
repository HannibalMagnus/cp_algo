#include<iostream>
#include <queue>

using namespace std;
using num=int;

int oblicz(int n, int k) {
  int wyniki[n + 1][k + 1];
  for (int i = 0; i <= n; i++)
    for (int j = 0; j <= k; j++)
      wyniki[i][j] = 0;

  for (int i = 0; i <= n; i++) {
    wyniki[i][0] = 1;
    for (int j = 1; j <= min(k, i); j++) {
      wyniki[i][j] += wyniki[i - 1][j];
      wyniki[i][j] += wyniki[i - 1][j - 1];
    }
  }
  return wyniki[n][k];
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    cout<<oblicz(10, 5);
}