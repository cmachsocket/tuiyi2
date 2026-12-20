#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAXN 505
#define P 10000000
using namespace std;
int b[MAXN][MAXN];
int main()
{
    srand(time(NULL));
    int n = 500, m = 10000000, tw = 10, tx = 10000000;
    printf("%d %d\n", n, m);
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            b[i][j] = rand() % tw + 1;
        }
    }
    for (int i = 1; i <= m; i++) {
        int x = rand() % n + 1, y = x;
        while (y == x)
            y = rand() % n + 1;
        if (x > y)
            swap(x, y);
        printf("%d %d %d %d\n", x, y, rand() % tx, b[x][y]);
    }
    return 0;
}
