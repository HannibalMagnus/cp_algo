#include <iostream>
#include <unordered_map>

using namespace std;

int a = 1, b = 2;

int f() {
    return a = 3, b;
}

int main() {
    cerr << f(); 
}