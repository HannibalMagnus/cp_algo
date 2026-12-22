#include <iostream>
#include <cstring>

using namespace std;

bool isSubstring(std::string string, std::string substring) {
    return string.find(substring) != std::string::npos;
}

int main() {
    string a, b;
    cin >> a >> b;
    printf(isSubstring(a, b) ? "Yes\n" : "No\n");
}