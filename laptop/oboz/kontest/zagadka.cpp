#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

int main(){
    int n;
    cin>>n;

    vector <int> numbers;

    while(n>1){
        for (int i = 9; i > 1; i--)
        {
            if(n%i==0){
                numbers.push_back(i);
                n/=i;
                i=0;
            }
        }
    }

    sort(numbers.begin(),numbers.end());

    for(auto i: numbers){
        cout<<i;
    }

    return 0;
}