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
class segtree{
    struct node
    {
        ll negmx=INT64_MIN;
        ll posmx=INT32_MIN;
        ll negmin=INT64_MAX;
        ll posmin=INT64_MAX;
        ll ans=INT64_MIN;
    };
    node *tree;
    public:
    segtree(ll arr[],ll n)
    {
        tree=new node[4*n];
        build(1,1,n,arr);
    }
    node merge(node a,node b)
    {
        node c;
        c.negmin=min(a.negmin,b.negmin);
        c.negmx=max(a.negmx,b.negmx);
        c.posmin=min(a.posmin,b.posmin);
        c.posmx=max(a.posmx,b.posmx);
        c.ans=max(a.ans,b.ans);
        c.ans=max(c.ans,a.posmx-b.posmin); 
        c.ans=max(c.ans,b.negmx-a.negmin); 
        return c;
    }
    void build(ll node,ll start,ll end,ll arr[])
    {
        if(start==end)
        {
            tree[node].negmin=arr[start]-start;
            tree[node].negmx=arr[start]-start;
            tree[node].posmin=arr[start]+start;
            tree[node].posmx=arr[start]+start;
            tree[node].ans=0;
            return;
        }
        ll mid=(start+end)/2;
        build(node*2,start,mid,arr);
        build(node*2+1,mid+1,end,arr);
        tree[node]=merge(tree[node*2],tree[node*2+1]);
        return;
    }
    void update(ll node,ll start,ll end,ll pos,ll val)
    {
        if(start==end&&pos==start)
        {
            tree[node].negmin=val-start;
            tree[node].negmx=val-start;
            tree[node].posmin=val+start;
            tree[node].posmx=val+start;
            tree[node].ans=0;
            return ;
        }
        ll mid=(start+end)/2;
        if(pos<=mid)update(node*2,start,mid,pos,val);
        else update(node*2+1,mid+1,end,pos,val);
        tree[node]=merge(tree[node*2],tree[node*2+1]);
    }
    node query(ll n,ll start,ll end,ll l,ll r)
    {
        if(start>r||end<l)
        {
            return node();
        }
        if(start>=l&&end<=r)
        {
            return tree[n];
        }
        ll mid=(start+end)/2;
        return merge(query(n*2+1,start,mid,l,r),query(n*2+1,mid+1,end,l,r));
    }
};
void solve()
{
    ll n,q;
    cin>>n>>q;
    ll arr[n+1];
    for(int i=1;i<=n;i++)
    {
        cin>>arr[i];
    }
    segtree t=segtree(arr,n);
    cout<<t.query(1,1,n,1,n).ans<<endl;
    while(q--)
    {
        ll pos,val;
        cin>>pos>>val;
        t.update(1,1,n,pos,val);
        cout<<t.query(1,1,n,1,n).ans<<endl;
    }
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