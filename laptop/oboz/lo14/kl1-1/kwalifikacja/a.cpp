#include <iostream>

using namespace std;

int n, m;
char board[222][222];
int board1(int i, int j) {
    if (i >= n || i < 0 || j >= m || j < 0 ) return 0;
    return (board[i][j] == '#') ? 1 : 0;
}

bool dang(int i, int j) {
    if (i >= n || i < 0 || j >= m || j < 0 ) return true;
    if (board1(i - 1, j) + board1(i + 1, j) + board1(i, j - 1) + board1(i, j + 1) >= 2 || board[i][j] == '#') return true;
    return false;
}

void print() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) printf("%c", board[i][j]);
        printf("\n");
    }
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) board[i][j] = '.';
    int i = 0, j = 0, d = 1;
    while (true) {
        board[i][j] = '#';
        switch (d) {
            case 1:
                if (!dang(i, j + 1)) j++;
                else if (!dang(i + 1, j)) {
                    d++;
                    i++;
                } else {
                    print();
                    return 0;
                }
            break;
            case 2:
                if (!dang(i + 1, j)) i++;
                else if (!dang(i, j - 1)) {
                    d++;
                    j--;
                } else {
                    print();
                    return 0;
                }
            break;
            case 3:
                if (!dang(i, j - 1)) j--;
                else if (!dang(i - 1, j)) {
                    d++;
                    i--;
                } else {
                    print();
                    return 0;
                }
            break;
            case 4:
                if (!dang(i - 1, j)) i--;
                else if (!dang(i, j + 1)) {
                    d = 1;
                    j++;
                } else {
                    print();
                    return 0;
                }
            break;
        }
    }
}