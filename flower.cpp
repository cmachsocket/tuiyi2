#include <algorithm>
#include <list>
#include <queue>
#include <stdio.h>
#include <string.h>
#define MAXN 505
using namespace std;
class node {
public:
    int y, w;
    node(int yy, int ww)
    {
        y = yy, w = ww;
    }
};
class egde {
public:
    int x, y, w;
} e[MAXN * MAXN];
priority_queue<int> a[MAXN][MAXN];
list<node> g[MAXN];
int n, m, b[MAXN][MAXN], tx, ty, tw, tt, tot, sum, f[MAXN], f1, f2, ans = -1;
char *p1, *p2, buf[100000];
#define nc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
int read()
{
    int x = 0, f = 1;
    char ch = nc();
    while (ch < 48 || ch > 57) {
        if (ch == '-')
            f = -1;
        ch = nc();
    }
    while (ch >= 48 && ch <= 57)
        x = x * 10 + ch - 48, ch = nc();
    return x * f;
}
inline bool cmp(egde x, egde y)
{
    return x.w < y.w;
}
inline int findd(int x)
{
    if (x == f[x])
        return x;
    return f[x] = findd(f[x]);
}
void dfs(int x, int fa, int w)
{
    if (x == n) {
        ans = w;
        return;
    }
    for (auto it : g[x]) {
        if (it.y == fa)
            continue;
        // printf("%d %d %d!!\n", x, it.y, it.w);
        dfs(it.y, x, max(w, it.w));
    }
}
int main()
{

    n = read(), m = read();
    for (int i = 1; i <= m; i++) {
        tx = read(), ty = read(), tw = read(), tt = read();
        if (tx > ty)
            swap(tx, ty);
        b[tx][ty] = tt;
        if (a[tx][ty].size() < 1uL * tt)
            a[tx][ty].push(tw);
        else {
            if (tw < a[tx][ty].top()) {
                a[tx][ty].pop();
                a[tx][ty].push(tw);
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        f[i] = i;
        for (int j = i + 1; j <= n; j++) {
            if (!b[i][j] or a[i][j].size() < 1uL * b[i][j])
                continue;
            e[++tot].x = i;
            e[tot].y = j, e[tot].w = a[i][j].top();
        }
    }

    sort(e + 1, e + 1 + tot, cmp);
    for (int i = 1; i <= tot; i++) {
        f1 = findd(e[i].x), f2 = findd(e[i].y);
        if (f1 != f2) {
            f[f1] = f2;
            sum++;
            g[e[i].x].push_back(node(e[i].y, e[i].w));
            g[e[i].y].push_back(node(e[i].x, e[i].w));
        }

        if (sum >= n - 1) {
            break;
        }
    }

    dfs(1, 0, 0);
    if (ans < 0)
        printf("Senren*Banka");
    else
        printf("%d", ans);
    return 0;
}
