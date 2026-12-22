/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>

using namespace std;

int main()
{
    
    int n, t, ta, tb;
    int s = 0;
    cin >> n;
    
    for(int i=0; i<n; i++){
        cin >> t >> ta >> tb;
        if(t>ta&&t>tb){
            t = 0;
        }else if(ta>tb){
            ta = 0;
        }else{
            tb = 0;
        }
        
        s += t + ta + tb;
    }
    
    cout << s;

    return 0;
}
