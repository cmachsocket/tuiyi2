#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll read()
{
    ll x;scanf("%lld",&x);return x;
}
int n,m,k,p,a[1010][1010];
priority_queue<ll>q;
ll f[1000010],g[1000010],ans;
int main()
{
    // freopen("1.in","r",stdin);
    n=read();m=read();k=read();p=read();
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            a[i][j]=read();
    for(int i=1;i<=n;i++)
    {
        ll sum=0;
        for(int j=1;j<=m;j++)
            sum+=a[i][j];
        q.push(sum);
    }
    for(int i=1;i<=k;i++)
    {
        ll t=q.top();
        q.pop();
        f[i]=f[i-1]+t;
        q.push(t-m*p);
    }
    while(q.size())
        q.pop();
    for(int j=1;j<=m;j++)
    {
        ll sum=0;
        for(int i=1;i<=n;i++)
            sum+=a[i][j];
        q.push(sum);
    }
    for(int i=1;i<=k;i++)
    {
        ll t=q.top();
        q.pop();
        g[i]=g[i-1]+t;
        q.push(t-n*p);
    }
    ans=-1e18;
    for(int i=0;i<=k;i++)
        ans=max(ans,f[i]+g[k-i]-1ll*i*(k-i)*p);
    cout<<ans;
}