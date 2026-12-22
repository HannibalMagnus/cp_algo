#include<bits/stdc++.h>
using namespace std;

int main(){
    
    int n, m, subtask;
    cin >> n >> m >> subtask;
    string s[n];
    for(int i = 0; i < n; i++){
        cin >> s[i];
    }
    // cout << "CZEKAJ " << 5 << "\n";
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            if(s[i - 1][j - 1] == '1'){
                cout << "BADAJ " << i << " " << j << endl;
                int x;
                cin >> x;
            }
        }
    }
}