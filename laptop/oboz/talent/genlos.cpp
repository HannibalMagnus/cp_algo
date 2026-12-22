#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

int main(){
    char s[26] = {'q','w','e','r','t','y','u','i','o','p','a','s','d','f','g','h','j','k','l','z','x','c','v','b','n','m'};
    srand(time(nullptr));
    cout<<s[rand()%26]<<" "<<s[rand()%26]<<" "<<s[rand()%26];
}