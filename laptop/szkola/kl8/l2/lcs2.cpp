#include <iostream>

using namespace std;
using num=int;

num tab[105][105];

int main()
{
    string a, b;
    cin>>a>>b;
    
    for(num i=0; i<a.length(); ++i)
    {
        for(num j=0; j<b.length(); ++j)
        {
            if(a[i]==b[j])
            {
                tab[i+1][j+1]=tab[i][j]+1;
            }
            else
            {
                tab[i+1][j+1]=max(tab[i][j+1], tab[i+1][j]);
            }
        }
    }
    
    string s;
    for (num i = 0; i < tab[a.length()][b.length()]; i++)
    {
        s+='0';
    }
    num index=s.length()-1;
    num i=a.length(),j=b.length();
    while(s[0]=='0')
    {
        if(tab[i-1][j]==tab[i][j])
        {
            i--;
        }
        else if (tab[i][j-1]==tab[i][j])
        {
            j--;
        }
        else
        {
            s[index]=a[i-1];
            i--;
            j--;
            index--;
        }
    }

    cout<<s;

    return 0;
}