#include <iostream>

using namespace std;
using num=int;

num tab[105][105], tab2[105][105];

int main()
{
    string a, b, c;
    cin>>a>>b>>c;
    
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
    
    string d;
    for (num i = 0; i < tab[a.length()][b.length()]; ++i)
    {
        d+='0';
    }
    num index=d.length()-1;
    num i=a.length(),j=b.length();
    while(d[0]=='0')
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
            d[index]=a[i-1];
            --i;
            --j;
            --index;
        }
    }

    for(num i=0; i<c.length(); ++i)
    {
        for(num j=0; j<d.length(); ++j)
        {
            if(c[i]==d[j])
            {
                tab2[i+1][j+1]=tab2[i][j]+1;
            }
            else
            {
                tab2[i+1][j+1]=max(tab2[i][j+1], tab2[i+1][j]);
            }
        }
    }

    cout<<tab2[c.length()][d.length()];

    return 0;
}