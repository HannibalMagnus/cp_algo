#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

vector <int> out;
int elves[814753][6];
int location[814753][6];

bool comp(int a, int b) {
    int cnta = 0, cntb = 0;
    for (int i = 0; i < 5; i++) {
        if (location[a][i] < location[b][i]) cnta++;
        else cntb++;
    }
    return cnta > cntb;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < n; i++) {
            scanf("%d", &elves[i][j]);
            location[elves[i][j]][j] = i;
        }
    }
    for (int i = 1; i <= n; i++) out.push_back(i);
    sort(out.begin(), out.end(), comp);
    for (auto i : out) printf("%d ", i);
    printf("\n");
}