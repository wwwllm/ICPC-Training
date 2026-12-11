#include <bits/stdc++.h>

#define int long long
using namespace std;

struct Basis
{
    long long p[64], d[64];
    int cnt = 0;
    bool can_zero;
    int r = 0;
    Basis()
    {
        memset(p, 0, sizeof(p));
        can_zero = 0;
    }

    int get_r()
    {
        return r;
    }
    bool contain(int x)
    {
        for (int i = 62; i >= 0; i--)
        {
            if (x >> i & 1)
            {
                if (!p[i])
                    return 0;
                x ^= p[i];
            }
        }
        return 1;
    }
    // 插入元素
    void insert(long long x)
    {
        for (int i = 62; i >= 0; i--)
        {
            if (!(x >> i))
                continue;
            if (!p[i])
            {
                p[i] = x;
                r++;
                return;
            }
            x ^= p[i];
        }
        can_zero = 1;
    }
    // 查询最大异或值
    long long query()
    {
        long long res = 0;
        for (int i = 62; i >= 0; i--)
        {
            res = max(res, res ^ p[i]);
        }
        return res;
    }
    // 合并线性基
    void merge(const Basis &b)
    {
        for (int i = 62; i >= 0; i--)
        {
            if (b.p[i])
                insert(b.p[i]);
        }
    }
    void rebuild()
    {
        cnt = 0;
        for (int i = 62; i >= 0; i--)
        {
            for (int j = i - 1; j >= 0; j--)
            {
                if ((p[i] >> j) & 1)
                    p[i] ^= p[j];
            }
        }

        for (int i = 0; i <= 62; i++)
        {
            if (p[i])
                d[cnt++] = p[i];
        }
    }

    long long kth(long long k)
    {
        if (can_zero)
            k--; // 如果原集合能异或出0，第k小要减1
        if (k >= (1LL << cnt))
            return -1;
        long long res = 0;
        for (int i = 0; i < cnt; i++)
        {
            if ((k >> i) & 1)
                res ^= d[i];
        }
        return res;
    }
};
const int mod = 998244353, N = 2e5;
vector<int> p2(N + 1, 1);
void init()
{
    for (int i = 1; i <= N; i++)
    {
        p2[i] = p2[i - 1] * 2 % mod;
    }
}
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    Basis B;
    for (int i = 0; i < n; i++)
    {
        B.insert(a[i]);
    }
    int ans = 0;
    if (B.can_zero)
    {
        (ans += p2[n - B.get_r()] - 1 + mod) %= mod;
    }
    ranges::sort(a);
    vector<int> cnt(n + 1);
    for (int i = 0; i < n; i)
    {
        int j = i;
        while (j < n && a[i] == a[j])
        {
            cnt[a[j]]++;
            j++;
        }
        B = Basis();
        int siz = 0;
        for (int d = 1; d <= a[i] / d; d++)
        {
            if (a[i] % d == 0)
            {
                if (d * d == a[i])
                {
                    if (cnt[d])
                        B.insert(d);
                    siz += cnt[d];
                }
                else
                {
                    if (cnt[d])
                        B.insert(d);
                    siz += cnt[d];
                    if (cnt[a[i] / d])
                        B.insert(a[i] / d);
                    siz += cnt[a[i] / d];
                }
            }
        }
        if (B.contain(a[i]))
        {
            (ans += p2[siz - B.get_r()]) %= mod;
        }
        i = j;
    }
    cout << ans << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    init();
    while (t--)
        solve();
    return 0;
}