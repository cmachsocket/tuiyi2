#include <algorithm>
#include <cmath>
#include <stdio.h>
#define MAXN 100005
#define P1 1000000000
#define P2 100000
#define MAXK 505
#define ll long long
using namespace std;
class node {
public:
    ll b[MAXK], sm[MAXN];
    ll s;
    int l, r;
} t[MAXK];
class egd {
public:
    ll x, id, k;
} a[MAXN];
class ee {
public:
    ll w;
    int id;
} w[MAXN];
inline bool cmp(egd x, egd y)
{
    return x.k < y.k;
}
inline bool cmpw(ee x, ee y)
{
    return x.w < y.w;
}
ll las = 0, tl, tr, tk, ty, ku;
int n, m, bel[MAXN], sn, op;

ll L, R, K, X;
inline void pushdown(int k)
{
    a[t[k].l].x = t[k].b[1];
    t[k].s = a[t[k].l].x;
    for (int i = t[k].l + 1; i <= t[k].r; i++) {
        a[i].x = a[i - 1].x + t[k].b[i - t[k].l + 1];
        t[k].s += a[i].x;
    }
}
inline void pushup(int k)
{
    t[k].b[1] = a[t[k].l].x;
    for (int i = t[k].l + 1; i <= t[k].r; i++) {
        t[bel[i]].b[i - t[bel[i]].l + 1] = a[i].x - a[i - 1].x;
    }
}
inline void mkku()
{
    ku = (n - 1) / sn + 1;
    for (int i = 1; i <= n; i++) {
        bel[i] = (i - 1) / sn + 1;
        t[bel[i]].s += a[i].x;
    }
    for (int i = 1;; i++) {
        t[i].l = (i - 1) * sn + 1;
        t[i].r = min(i * sn, n);
        sort(a + t[i].l, a + t[i].r + 1, cmp);
        if (t[i].r == n)
            break;
    }
    for (int i = 1; i <= n; i++) {
        if (t[bel[i]].l == i)
            t[bel[i]].b[1] = a[i].x;
        else
            t[bel[i]].b[i - t[bel[i]].l + 1] = a[i].x - a[i - 1].x;
    }
    for (int i = 1; i <= ku; i++) {
        int k = t[i].l;
        for (int j = 1; j <= n; j++) {
            t[i].sm[j] = t[i].sm[j - 1];
            if (a[k].k == j) {
                t[i].sm[j]++;
                if (k != t[i].r)
                    k++;
            }
            // printf("%d %d %lld @!!\n", i, j, t[i].sm[j]);
        }
    }
}
inline ll qask(int l, int r)
{
    ll k = bel[l], ans = 0;
    pushdown(k);
    for (int i = t[k].l; i <= t[k].r; i++) {
        if (l <= a[i].id and a[i].id <= r)
            ans += a[i].x;
    }
    if (bel[l] == bel[r])
        return ans;
    k = bel[r];
    pushdown(k);
    for (int i = t[k].l; i <= t[k].r; i++) {
        if (l <= a[i].id and a[i].id <= r)
            ans += a[i].x;
    }
    for (int k = bel[l] + 1; k < bel[r]; k++) {
        ans += t[k].s;
    }
    return ans;
}
inline void ch(int l, int r)
{
    int k = bel[l];
    pushdown(k);
    for (int i = t[k].l; i <= t[k].r; i++) {
        if (l <= a[i].id and a[i].id <= r and a[i].k >= tk) {
            a[i].x += ty;
            t[k].s += ty;
            if (i == t[k].l)
                t[k].b[1] = a[i].x;
            else
                t[k].b[i - t[k].l + 1] = a[i].x - a[i].id;
        }
    }
    pushup(k);
    if (bel[l] == bel[r])
        return;
    k = bel[r];
    pushdown(k);
    for (int i = t[k].l; i <= t[k].r; i++) {
        if (l <= a[i].id and a[i].id <= r and a[i].k >= tk) {
            a[i].x += ty;
            t[k].s += ty;
            if (i == t[k].l)
                t[k].b[1] = a[i].x;
            else
                t[k].b[i - t[k].l + 1] = a[i].x - a[i].id;
        }
    }
    pushup(k);
    for (int k = bel[l] + 1; k < bel[r]; k++) {
        if (tk > n)
            continue;
        int pos = t[k].sm[tk - 1] + t[k].l;
        t[k].s += (t[k].r - pos + 1) * ty;
        // printf("%d %d %lld %d dfs\n", t[k].l, t[k].r, t[k].s, pos);
        t[k].b[pos - t[k].l + 1] += ty;
        t[k].b[t[k].r + 1 - t[k].l + 1] -= ty;
    }
}
int main()
{
    scanf("%d%d", &n, &m);
    sn = sqrt(n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i].x);
        a[i].id = i;
    }
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &w[i].w);
        w[i].id = i;
    }
    sort(w + 1, w + 1 + n, cmpw);
    for (int i = 1; i <= n; i++) {
        a[w[i].id].k = i;
    }
    mkku();
    for (int i = 1; i <= m; i++) {
        scanf("%d%lld%lld", &op, &L, &R);
        tl = (L + las) % n + 1, tr = (R + las) % n + 1;
        // tl = L, tr = R;
        // printf("%lld %lld %lld ?\n", tl, tr, las);
        if (tl > tr)
            swap(tl, tr);
        if (op == 1) {
            las = qask(tl, tr);
            printf("%lld\n", las);
        } else {
            scanf("%lld%lld", &K, &X);
            tk = (K + las) % P1, ty = (X + las) % P2 + 1;
            // tk = K, ty = X;
            // printf("%lld %lld %lld ?\n", tl, tr, las);
            // printf("%lld %lld %lld !\n", tk, ty, las);
            tk = lower_bound(w + 1, w + 1 + n, (ee) { tk, 0 }, cmpw) - w;
            // printf("%lld !\n", tk);
            ch(tl, tr);
        }
    }
    // for (int i = 1; i <= n; i++)
    // {
    //     printf("%lld ", qask(i, i));
    // }
    return 0;
}
