#include <iostream>
#include <vector>
typedef long long ll;

using namespace std;

vector <int> test = {1, 2, 3};

int main() {
    for (auto i: test) i++;
    for (auto &i: test) i += 2;
    for (auto i: test) printf("%d ", i);
    printf("\n");
}