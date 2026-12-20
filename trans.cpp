#include <stdio.h>
#include <string.h>
#define MAXN 100005
#define ll long long
using namespace std;
const ll p = 1000000007;
ll f[5], a[5][5];
ll n, T;
inline void mul()
{
	ll tmp[5];
	memset(tmp, 0, sizeof(tmp));
	for (int i = 1; i <= 2; i++)
	{
		for (int j = 1; j <= 2; j++)
		{
			tmp[i] = (tmp[i] + f[j] * a[i][j] % p) % p;
		}
	}
	for (int i = 1; i <= 2; i++)
	{
		f[i] = tmp[i];
	}
}
inline void sm()
{
	ll tmp[5][5];
	memset(tmp, 0, sizeof(tmp));
	for (int l = 1; l <= 2; l++)
		for (int i = 1; i <= 2; i++)
			for (int j = 1; j <= 2; j++)
				tmp[i][j] = (tmp[i][j] + a[i][l] * a[l][j] % p) % p;
	for (int i = 1; i <= 2; i++)
	{
		for (int j = 1; j <= 2; j++)
		{
			a[i][j] = tmp[i][j];
		}
	}
}
int main()
{
	//scanf("%lld", &T);
	f[1] = 1, f[2] = 0;
	a[1][1] = 0, a[1][2] = 1, a[2][1] = 2, a[2][2] = 1;
	scanf("%lld", &n);
	while (n)
	{
		if (n & 1)
			mul();
		sm();
		n >>= 1;
	}
	
	printf("%lld", f[1]);
	return 0;
}
