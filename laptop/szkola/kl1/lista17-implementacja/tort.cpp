#include <iostream>

using namespace std;

bool board[1005][1005];

int unifind[1005];
void clear() {
    for (int i = 0; i < 1005; i++) unifind[i] = i;
}

int find(int x) {
    return (unifind[x] == x) ? x : (unifind[x] = find(unifind[x]));
}
void uni(int a, int b) {
    unifind[find(a)] = find(b);
}

bool exists[1005];
int how_many_diffrent(int size) {
    for (int i = 1; i <= size; i++) {
        exists[find(i)] = true;
    }
    int cnt = 0;
    for (int i = 1; i <= size; i++) cnt += (int)exists[i];
    return cnt;
}

int main() {
    cin.tie(0);
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++) {
        char c;
        cin >> c;
        if (c == 'T') board[i][j] = true;
    }
    clear();
    for (int i = 1; i <= n; i++) {
        int first = -1;
        for (int j = 1; j <= m; j++)
         if (board[i][j]) {
            if (first == -1) first = j;
            else uni(first, j);
        }
    }
    int scr = how_many_diffrent(m);
    clear();
    for (int j = 1; j <= m; j++) {
        int first = -1;
        for (int i = 1; i <= n; i++)
         if (board[i][j]) {
            if (first == -1) first = i;
            else uni(first, i);
        }
    }
    scr = max(scr, how_many_diffrent(n));
    if (scr == 6) {
        string s;
        int x = 0;
        for (int i = 1; i <= n; i++) {
            s += ("|") + 1 * !x++;
            for (int j = 1; j <= m; j++) {
                s += (board[i][j]) ? "T" : "N";
            }
        }
        cout << s << "\n";
    }
    printf("%d\n", scr - 1);
}