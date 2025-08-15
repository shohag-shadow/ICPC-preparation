#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define ll long long int
#define endl '\n'
template <class T>
using pbds = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>; // find_by_order, order_of_key
#define all(v) v.begin(), v.end()
#define yes cout << "YES" << endl
#define no cout << "NO" << endl
#define M 1000000007
#define lcm(a, b) a *b / gcd(a, b)
#define memz(a) memset(a, 0, sizeof(a))
#define memn(a) memset(a, -1, sizeof(a))
ll dx[] = {1, 0, -1, 0, 1, -1, -1, 1};
ll dy[] = {0, 1, 0, -1, 1, 1, -1, -1};
struct Edge
{
    ll u,v,w,i;
    bool operator<(Edge &e)
    {
        return this->w<e.w;
    }
};
ll inf=1e15;
ll dist[400+1][400+1][400+1];
void solve()
{
    ll n,m,q;
    cin>>n>>m>>q;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            if(i==j)dist[0][i][j]=0;
            else dist[0][i][j]=inf;
        }
    }
    Edge edges[m+1];
    for(int i=1;i<=m;i++)
    {
        cin>>edges[i].u>>edges[i].v>>edges[i].w;
        dist[0][edges[i].u][edges[i].v]=1;
        dist[0][edges[i].v][edges[i].u]=1;
    }
    sort(edges+1,edges+m+1);
    for(int k=1;k<=n;k++)
    {
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                dist[0][i][j]=min(dist[0][i][j],dist[0][i][k]+dist[0][k][j]);
            }
        }
    }
    ll ind=0;
    for(int k=1;k<=m;k++)
    {
        ll u=edges[k].u;
        ll v=edges[k].v;
        edges[k].i=ind;
        if(dist[ind][u][v]==0)continue;
        ind++;
        edges[k].i=ind;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                dist[ind][i][j]=min({dist[ind-1][i][j],dist[ind-1][i][u]+dist[ind-1][v][j],dist[ind-1][i][v]+dist[ind-1][u][j]});
            }
        }
    }
    while(q--)
    {
        ll s,e,k;
        cin>>s>>e>>k;
        ll l=1,r=m;
        ll pos=0;
        while(l<=r)
        {
            ll m=(l+r)/2;
            if(dist[edges[m].i][s][e]<k)
            {
                pos=m;
                r=m-1; 
            }
            else l=m+1;
        }
        cout<<edges[pos].w<<" ";
    }
    cout<<endl;
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll tst=1;
    cin >> tst;
    for (ll test = 1; test <= tst; test++)
    {
        // cout<<"Case "<<test<<": ";
        solve();
    }
}
