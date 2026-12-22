#include <bits/stdc++.h>
#define ff first
#define ss second
#define pb push_back
#define ll long long
using namespace std;

bool comp(pair<pair<int, int>, int>a, pair<pair<int, int>, int>b)
{
    if(a.ff.ff==b.ff.ff) return a.ff.ss>b.ff.ss;
    else return a<b;
}
map<int, int>m;

vector<pair<pair<int, int>, int>>v;
vector<int>vpom;
const int base=(1<<20);

int ans[1000005];
int tree[2*base];

void update(int a, int val)
{
    a+=base, tree[a]=val, a/=2;
    while(a>0) 
    {
        tree[a]=max(tree[a*2], tree[a*2+1]);
        a/=2;
    }
}
int query(int a, int b)
{
    int wyn=0;
    a+=base-1, b+=base+1;
    while(a/2!=b/2)
    {
        if(a%2==0) wyn=max(wyn, tree[a+1]);
        if(b%2==1) wyn=max(wyn, tree[b-1]);
        a/=2, b/=2;
    }
    return wyn;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, a, b;
    cin >> n;
    for(int i=1; i<=n; i++)
    {
        cin >> a >> b;
        v.pb({{a+b, a}, i});
        vpom.pb(a);
    }
    sort(v.begin(), v.end(), comp);
    sort(vpom.begin(), vpom.end());

    int pom=1;
    for(int i=0; i<n; i++) 
    {
        if(m[vpom[i]]==0) m[vpom[i]]=pom, pom++;
    }

    for(int i=n-1; i>=0; i--)
    {
        int pocz=v[i].ff.ss, nr=v[i].ss;
        ans[nr]=query(1, m[pocz]);
        update(m[pocz], ans[nr]+1);
    }

    for(int i=1; i<=n; i++) cout << ans[i] << " ";
    cout << "\n";
   
    return 0;
}